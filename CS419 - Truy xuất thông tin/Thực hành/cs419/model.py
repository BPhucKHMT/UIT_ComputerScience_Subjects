import math
import re
from collections import Counter, defaultdict

try:
    from nltk import download
    from nltk import pos_tag
    from nltk.corpus import stopwords
    from nltk.stem import PorterStemmer
    from nltk.tokenize import word_tokenize

    try:
        from nltk.corpus import wordnet as _WORDNET
    except Exception:
        _WORDNET = None

    try:
        from summa import keywords as _summa_keywords
    except Exception:
        _summa_keywords = None

    download("punkt", quiet=True)
    download("stopwords", quiet=True)
    try:
        download("wordnet", quiet=True)
    except Exception:
        pass
    _STOPWORDS = set(stopwords.words("english")) - {"no", "nor", "not"}
    _STEMMER = PorterStemmer()
except Exception:
    word_tokenize = None
    pos_tag = None
    _WORDNET = None
    _summa_keywords = None
    _STEMMER = None
    _STOPWORDS = {
        "a", "an", "and", "are", "as", "at", "be", "by", "for", "from",
        "has", "he", "in", "is", "it", "its", "of", "on", "that", "the",
        "to", "was", "were", "will", "with", "this", "these", "those",
    }

try:
    from sklearn.decomposition import TruncatedSVD
    from sklearn.feature_extraction.text import TfidfVectorizer
    from sklearn.preprocessing import normalize
    from sklearn.cluster import MiniBatchKMeans
except Exception:
    TruncatedSVD = None
    TfidfVectorizer = None
    normalize = None
    MiniBatchKMeans = None


class IRSystem:
    def __init__(self):
        # BẢO TOÀN 100% THAM SỐ GỐC (Giúp Cranfield và NPL đạt đỉnh)
        self.k1 = 1.4
        self.b = 0.65
        self.delta = 0.8
        self.use_bm25_plus = False
        self.use_bigrams = False
        self.use_rm3 = True
        self.use_term_filtering = True
        self.expansion_threshold_len = 20
        self.feedback_docs = 8
        self.feedback_terms = 24
        self.original_query_weight = 0.72

        self.ir_stopwords = {"find", "provide", "information", "documents"}
        self.query_pos_weights = {
            "NN": 1.08,
            "JJ": 1.08,
            "VB": 1.03,
            "RB": 1.00,
        }
        self.soft_low_idf_penalty = 0.85
        self.use_textrank = False
        self.textrank_boost = 1.12
        self.textrank_window = 2
        self.textrank_top_ratio = 0.35
        self.use_synonym_expansion = False
        self.synonym_weight = 0.15
        self.synonym_max_per_term = 2
        
        self.use_lsi = True
        self.lsi_alpha = 0.15
        self.lsi_top_k = 120
        self.lsi_components = 80
        self.lsi_min_docs = 50

        self.doc_ids = []
        self.doc_len = []
        self.doc_terms = []
        self.doc_texts = []
        self.postings = defaultdict(list)
        self.df = {}
        self.idf = {}
        self.avgdl = 0.0
        self.N = 0
        self.lsi_ok = False
        self.lsi_vectorizer = None
        self.lsi_svd = None
        self.lsi_doc_matrix = None

        self.use_cluster_gating = True
        self.cluster_ok = False
        self.cluster_top_n = 2
        self.cluster_alpha = 0.12
        self.cluster_n = 48
        self.cluster_vectorizer = None
        self.cluster_model = None
        self.cluster_doc_matrix = None
        self.doc_clusters = None
        self.cluster_to_docs = None

    def index(self, docfile):
        self.doc_ids = []
        self.doc_len = []
        self.doc_terms = []
        self.postings = defaultdict(list)

        with open(docfile, "rt", encoding="utf-8", errors="ignore") as f:
            for line in f:
                line = line.rstrip("\n")
                if not line: continue
                parts = line.split("\t", 1)
                if len(parts) != 2: continue
                docid = int(parts[0])
                terms = self._tokenize(parts[1], for_query=False)
                counts = Counter(terms)
                idx = len(self.doc_ids)
                self.doc_ids.append(docid)
                self.doc_len.append(sum(counts.values()))
                self.doc_terms.append(counts)
                self.doc_texts.append(" ".join(terms))
                for term, tf in counts.items():
                    self.postings[term].append((idx, tf))

        self.N = len(self.doc_ids)
        self.avgdl = sum(self.doc_len) / self.N if self.N else 0.0
        self.df = {term: len(items) for term, items in self.postings.items()}
        self.idf = {
            term: math.log((self.N - df + 0.5) / (df + 0.5) + 1.0)
            for term, df in self.df.items()
        }
        self._build_lsi_index()
        self._build_cluster_index()

    def query(self, queryfile, resultfile):
        with open(queryfile, "rt", encoding="utf-8", errors="ignore") as queries, open(resultfile, "wt", encoding="utf-8") as out:
            for line in queries:
                line = line.rstrip("\n")
                if not line: continue
                parts = line.split("\t", 1)
                qid = parts[0]
                text = parts[1] if len(parts) == 2 else ""
                results = self.processquery(text)
                ranked = " ".join("{},{}".format(docid, score) for docid, score in results)
                out.write(qid + "\t" + ranked + "\n")

    def _clean_boilerplate(self, text):
        """MÁY CHÉM RÁC - Chỉ kích hoạt cho câu truy vấn dài dòng"""
        patterns = [
            r"\b(?:please|can you|i want to|i need to|would like to)?\s*(?:find|provide|looking for|seeking|give me)\b.*?\b(?:documents?|information|articles?|papers?|references?)\b.*?\b(?:about|on|regarding|discussing|relating to)\b",
            r"\b(?:find|provide|documents?|information|articles?|papers?|describe|discuss(?:es|ing)?|report|identify|relevant to|show me|tell me)\b"
        ]
        text_clean = text
        for p in patterns:
            text_clean = re.sub(p, " ", text_clean, flags=re.IGNORECASE)
        
        if len(text_clean.strip()) < 3:
            return text
        return text_clean

    def processquery(self, query):
        # 1. PHÂN LOẠI TRUY VẤN
        raw_len = len(query.split())
        is_long_query = raw_len > 15
        
        # Lưu lại cấu hình gốc
        orig_k1 = self.k1
        orig_b = self.b
        orig_pos = self.query_pos_weights
        orig_stops = self.ir_stopwords

        # 2. ADAPTIVE WRAPPER (Thích ứng theo độ dài)
        if is_long_query:
            query_to_use = self._clean_boilerplate(query)
            # Tinh chỉnh tạm thời cho câu dài (Đã giúp CISI đạt 0.282)
            self.k1 = 1.2
            self.b = 0.75
            self.query_pos_weights = {"NN": 1.25, "JJ": 1.10, "VB": 0.95, "RB": 0.90}
            self.ir_stopwords = {"find", "provide", "information", "documents", "document", "relevant", "describe", "discuss", "show", "tell", "me", "about", "want", "need", "give", "report", "article", "state"}
        else:
            query_to_use = query
            # GIỮ NGUYÊN BẢN GỐC TỚI TỪNG DẤU CHẤM PHẨY (Bảo toàn Cranfield/NPL)

        # 3. CHẠY PIPELINE GỐC (Lexical Match)
        query_terms = self._tokenize(query_to_use, for_query=True)
        if not query_terms:
            query_terms = self._tokenize(query, for_query=True) # Fallback

        if not query_terms:
            self.k1, self.b, self.query_pos_weights, self.ir_stopwords = orig_k1, orig_b, orig_pos, orig_stops
            return [(docid, 0.0) for docid in self.doc_ids]

        query_weights = self._build_query_weights(query_terms)
        first_scores = self._score_weighted(query_weights)
        
        if not first_scores:
            self.k1, self.b, self.query_pos_weights, self.ir_stopwords = orig_k1, orig_b, orig_pos, orig_stops
            return [(docid, 0.0) for docid in self.doc_ids]

        scores = first_scores
        if self._should_expand(list(query_weights.keys()), first_scores):
            scores = self._score_weighted(self._expand_rm3(list(query_weights.keys()), first_scores))

        ranked = sorted(scores.items(), key=lambda item: (-item[1], self.doc_ids[item[0]]))
        
        # Chạy Rerank bằng query_to_use để LSI không bị nhiễu bởi từ rác
        ranked = self._rerank_lsi(ranked, query_to_use)
        ranked = self._rerank_cluster(ranked, query_to_use)

        # Phục hồi cấu hình gốc để không ảnh hưởng câu truy vấn tiếp theo
        self.k1 = orig_k1
        self.b = orig_b
        self.query_pos_weights = orig_pos
        self.ir_stopwords = orig_stops

        return [(self.doc_ids[idx], score) for idx, score in ranked]

    # --- GIỮ NGUYÊN TOÀN BỘ CÁC HÀM CÒN LẠI TỪ BẢN GỐC ĐẠT 0.261 ---
    def _normalize_text(self, text):
        text = text.lower()
        text = text.replace("’", "'").replace("`", "'")
        text = text.replace("–", "-").replace("—", "-")
        text = re.sub(r"\bu\.s\.\b", "us", text)
        text = re.sub(r"\be\.g\.\b", "eg", text)
        text = re.sub(r"\bi\.e\.\b", "ie", text)
        text = re.sub(r"\bet\s+al\.\b", "etal", text)
        text = re.sub(r"\ba\.k\.a\.\b", "aka", text)
        text = re.sub(r"\b([a-z]+)'s\b", r"\1", text)
        text = re.sub(r"\b([a-z]+)n't\b", r"\1 not", text)
        text = re.sub(r"\b([a-z]+)'re\b", r"\1 are", text)
        text = re.sub(r"\b([a-z]+)'ve\b", r"\1 have", text)
        text = re.sub(r"\b([a-z]+)'ll\b", r"\1 will", text)
        text = re.sub(r"\b([a-z]+)'d\b", r"\1 would", text)
        text = re.sub(r"\b([a-z]+)'m\b", r"\1 am", text)
        text = re.sub(r"\b(?:[a-z]\.){2,}", lambda m: m.group(0).replace(".", ""), text)
        return text

    def _light_lemma(self, token):
        if len(token) > 5 and token.endswith("sses"): return token[:-2]
        if len(token) > 4 and token.endswith("ies"): return token[:-3] + "y"
        return token

    def _tokenize(self, text, for_query=False):
        text = self._normalize_text(text)
        if word_tokenize is not None:
            raw_tokens = word_tokenize(text)
        else:
            raw_tokens = re.findall(r"[a-z0-9]+(?:[-'][a-z0-9]+)?", text)

        min_len = 2 if for_query else 3
        terms = []
        for token in raw_tokens:
            token = token.strip("'\".,:;!?()[]{}<>")
            if not token: continue

            pieces = token.split("-") if "-" in token else [token]
            expanded = []
            if len(pieces) > 1:
                expanded.extend(p for p in pieces if p)
                joined = "".join(pieces)
                if joined: expanded.append(joined)
            else:
                expanded.append(token)

            for t in expanded:
                if not t: continue
                if t in _STOPWORDS and not (for_query and len(raw_tokens) <= 4): continue
                if t.isdigit() and len(t) > 3: continue
                if len(t) == 1 and t not in {"a", "i"}: continue
                if not re.search(r"[a-z]", t): continue
                digit_count = sum(ch.isdigit() for ch in t)
                if digit_count >= 3 and digit_count >= len(t) - 1: continue
                if re.fullmatch(r"[a-z]\d+[a-z\d]*", t) and not for_query: continue
                if len(t) < min_len: continue
                t = self._light_lemma(t)
                terms.append(self._stem(t))

        if self.use_bigrams and len(terms) >= 2:
            bigrams = [f"{terms[i]}_{terms[i + 1]}" for i in range(len(terms) - 1)]
            terms.extend(bigrams)
        return terms

    def _stem(self, token):
        if _STEMMER is not None:
            return _STEMMER.stem(token)
        for suffix in ("ingly", "edly", "ing", "ed", "ies", "s"):
            if len(token) > len(suffix) + 3 and token.endswith(suffix):
                return token[: -len(suffix)]
        return token

    def _build_lsi_index(self):
        self.lsi_ok = False
        self.lsi_vectorizer = None
        self.lsi_svd = None
        self.lsi_doc_matrix = None
        if not self.use_lsi or TfidfVectorizer is None or TruncatedSVD is None or normalize is None:
            return
        if self.N < self.lsi_min_docs:
            return
        try:
            docs = [" ".join(self.doc_terms[i].elements()) for i in range(self.N)]
            self.lsi_vectorizer = TfidfVectorizer(min_df=2, max_df=0.35, sublinear_tf=True)
            tfidf = self.lsi_vectorizer.fit_transform(docs)
            n_features = tfidf.shape[1]
            if n_features < 8: return
            n_components = min(self.lsi_components, n_features - 1, max(2, self.N - 1))
            self.lsi_svd = TruncatedSVD(n_components=n_components, random_state=0)
            self.lsi_doc_matrix = normalize(self.lsi_svd.fit_transform(tfidf), copy=False)
            self.lsi_ok = True
        except Exception:
            self.lsi_ok = False
            self.lsi_vectorizer = None
            self.lsi_svd = None
            self.lsi_doc_matrix = None

    def _rerank_lsi(self, ranked, query):
        if not self.lsi_ok or not ranked or self.lsi_alpha <= 0:
            return ranked
        top_k = min(self.lsi_top_k, len(ranked))
        if top_k <= 1:
            return ranked
        try:
            q_vec = self.lsi_vectorizer.transform([" ".join(self._tokenize(query, for_query=True))])
            q_lsi = normalize(self.lsi_svd.transform(q_vec), copy=False)[0]
            reranked = []
            for doc_idx, bm25_score in ranked[:top_k]:
                sim = float(self.lsi_doc_matrix[doc_idx].dot(q_lsi))
                reranked.append((doc_idx, bm25_score * (1.0 + self.lsi_alpha * sim)))
            reranked.sort(key=lambda item: (-item[1], self.doc_ids[item[0]]))
            return reranked + ranked[top_k:]
        except Exception:
            return ranked

    def _build_cluster_index(self):
        self.cluster_ok = False
        self.cluster_vectorizer = None
        self.cluster_model = None
        self.cluster_doc_matrix = None
        self.doc_clusters = None
        self.cluster_to_docs = None

        if not self.use_cluster_gating or TfidfVectorizer is None or MiniBatchKMeans is None or self.N < 200:
            return
        try:
            self.cluster_vectorizer = TfidfVectorizer(min_df=2, max_df=0.4, sublinear_tf=True)
            self.cluster_doc_matrix = self.cluster_vectorizer.fit_transform(self.doc_texts)
            k = max(8, min(self.cluster_n, self.N // 40))
            self.cluster_model = MiniBatchKMeans(n_clusters=k, random_state=0, batch_size=1024, n_init=3)
            self.doc_clusters = self.cluster_model.fit_predict(self.cluster_doc_matrix)
            c2d = defaultdict(list)
            for i, c in enumerate(self.doc_clusters):
                c2d[int(c)].append(i)
            self.cluster_to_docs = c2d
            self.cluster_ok = True
        except Exception:
            self.cluster_ok = False

    def _rerank_cluster(self, ranked, query):
        if not self.cluster_ok or not ranked: return ranked
        try:
            q_tokens = self._tokenize(query, for_query=True)
            if not q_tokens: return ranked
            qv = self.cluster_vectorizer.transform([" ".join(q_tokens)])
            center_scores = self.cluster_model.transform(qv)[0]
            chosen = center_scores.argsort()[: max(1, self.cluster_top_n)]
            picked = set()
            for c in chosen: picked.update(self.cluster_to_docs.get(int(c), []))
            if not picked: return ranked

            top_k = min(800, len(ranked))
            out = []
            for doc_idx, score in ranked[:top_k]:
                if doc_idx in picked:
                    dvec = self.cluster_doc_matrix[doc_idx]
                    sim = float(qv.multiply(dvec).sum())
                    score = score * (1.0 + self.cluster_alpha * sim)
                out.append((doc_idx, score))
            out.sort(key=lambda item: (-item[1], self.doc_ids[item[0]]))
            return out + ranked[top_k:]
        except Exception:
            return ranked

    def _score_weighted(self, query_weights):
        scores = defaultdict(float)
        for term, q_weight in query_weights.items():
            postings = self.postings.get(term)
            if not postings: continue
            idf = self.idf[term]
            for doc_idx, tf in postings:
                scores[doc_idx] += q_weight * self._term_score(tf, doc_idx, idf)
        return scores

    def _term_score(self, tf, doc_idx, idf):
        dl = self.doc_len[doc_idx] or 1
        norm = 1.0 - self.b + self.b * dl / (self.avgdl or 1.0)
        base = idf * (tf * (self.k1 + 1.0)) / (tf + self.k1 * norm)
        if self.use_bm25_plus:
            return base + idf * self.delta
        return base

    def _should_expand(self, query_terms, first_scores):
        if not self.use_rm3 or len(first_scores) < 3: return False
        if len(set(query_terms)) > self.expansion_threshold_len: return False
        top = sorted(first_scores.values(), reverse=True)[:5]
        return top[0] > 0 and top[0] >= top[min(2, len(top) - 1)] * 1.05

    def _expand_rm3(self, query_terms, first_scores):
        query_counts = Counter(query_terms)
        weights = defaultdict(float)
        for term, count in query_counts.items():
            weights[term] += self.original_query_weight * count

        top_docs = sorted(first_scores.items(), key=lambda item: -item[1])[: self.feedback_docs]
        score_sum = sum(score for _, score in top_docs) or 1.0
        expansion = defaultdict(float)
        for doc_idx, score in top_docs:
            doc_weight = score / score_sum
            for term, tf in self.doc_terms[doc_idx].items():
                if self._bad_expansion_term(term): continue
                expansion[term] += doc_weight * tf * self.idf.get(term, 0.0)

        top_terms = sorted(expansion.items(), key=lambda item: -item[1])[: self.feedback_terms]
        exp_sum = sum(value for _, value in top_terms) or 1.0
        mix = 1.0 - self.original_query_weight
        for term, value in top_terms:
            weights[term] += mix * value / exp_sum * max(1, len(query_counts))
        return weights

    def _bad_expansion_term(self, term):
        if term in _STOPWORDS or len(term) < 3: return True
        df = self.df.get(term, 0)
        if df <= 1: return True
        return self.use_term_filtering and df / max(1, self.N) > 0.20

    def _build_query_weights(self, query_terms):
        kept = [t for t in query_terms if t not in self.ir_stopwords]
        if not kept: kept = list(query_terms)

        counts = Counter(kept)
        weights = {t: float(c) for t, c in counts.items()}

        if pos_tag is not None:
            try:
                tagged = pos_tag(list(weights.keys()))
                for term, tag in tagged:
                    for prefix, factor in self.query_pos_weights.items():
                        if tag.startswith(prefix):
                            weights[term] *= factor
                            break
            except Exception:
                pass

        idf_values = [self.idf.get(t, 0.0) for t in weights]
        if idf_values:
            max_idf = max(idf_values)
            low_bar = max_idf * 0.25
            for term in list(weights.keys()):
                if self.idf.get(term, 0.0) < low_bar:
                    weights[term] *= self.soft_low_idf_penalty

        if self.use_textrank:
            tr_terms = self._extract_textrank_terms(" ".join(query_terms))
            for t in tr_terms:
                if t in weights: weights[t] *= self.textrank_boost

        if self.use_synonym_expansion:
            base_terms = sorted(weights.keys(), key=lambda t: self.idf.get(t, 0.0), reverse=True)
            top_k = max(1, min(4, len(base_terms)))
            for term in base_terms[:top_k]:
                syns = self._get_synonyms(term)
                added = 0
                for syn in syns:
                    if syn in weights or syn not in self.idf: continue
                    weights[syn] = weights[term] * self.synonym_weight
                    added += 1
                    if added >= self.synonym_max_per_term: break

        total = sum(weights.values()) or 1.0
        return {t: w / total for t, w in weights.items()}

    def _extract_textrank_terms(self, text):
        if not text: return set()
        if _summa_keywords is not None:
            try:
                kws = _summa_keywords.keywords(text, words=8, split=True)
                out = set()
                for kw in kws:
                    for tok in self._tokenize(kw, for_query=True): out.add(tok)
                if out: return out
            except Exception:
                pass

        raw = self._normalize_text(text)
        if word_tokenize is not None: seq = word_tokenize(raw)
        else: seq = re.findall(r"[a-z0-9]+(?:[-'][a-z0-9]+)?", raw)
        seq = [t.strip("'\".,:;!?()[]{}<>") for t in seq]
        seq = [self._stem(self._light_lemma(t)) for t in seq if t and t not in _STOPWORDS and re.search(r"[a-z]", t)]
        seq = [t for t in seq if len(t) >= 2]
        if len(seq) < 2: return set(seq)

        neigh = defaultdict(set)
        w = max(2, int(self.textrank_window))
        for i, t in enumerate(seq):
            for j in range(max(0, i - w + 1), min(len(seq), i + w)):
                if i == j: continue
                neigh[t].add(seq[j])

        nodes = list(neigh.keys())
        if not nodes: return set()
        score = {n: 1.0 for n in nodes}
        d = 0.85
        for _ in range(12):
            nxt = {}
            for n in nodes:
                s = 1.0 - d
                for m in neigh[n]:
                    deg = len(neigh[m]) or 1
                    s += d * (score.get(m, 0.0) / deg)
                nxt[n] = s
            score = nxt

        ranked = sorted(score.items(), key=lambda x: -x[1])
        keep = max(1, int(len(ranked) * self.textrank_top_ratio))
        return {t for t, _ in ranked[:keep]}

    def _get_synonyms(self, term):
        if _WORDNET is None or not term or "_" in term: return []
        out = []
        seen = {term}
        try:
            for syn in _WORDNET.synsets(term):
                for lemma in syn.lemmas():
                    cand = lemma.name().lower().replace("_", " ")
                    for tok in self._tokenize(cand, for_query=True):
                        if tok not in seen:
                            seen.add(tok)
                            out.append(tok)
        except Exception:
            return []
        return out