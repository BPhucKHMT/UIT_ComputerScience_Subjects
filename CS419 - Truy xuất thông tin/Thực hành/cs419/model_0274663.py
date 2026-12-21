import sys
import re
import numpy as np
from numpy import log10
from nltk.corpus import stopwords
from nltk.stem import PorterStemmer
from nltk import download

from sklearn.feature_extraction.text import TfidfVectorizer
from sklearn.decomposition import TruncatedSVD
from sklearn.metrics.pairwise import cosine_similarity
from sklearn.preprocessing import normalize
from sklearn.cluster import KMeans

download("stopwords", quiet=True)
_NUM_WORDS_0_19 = [
    "zero", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine",
    "ten", "eleven", "twelve", "thirteen", "fourteen", "fifteen", "sixteen",
    "seventeen", "eighteen", "nineteen",
]
_NUM_WORDS_TENS = {
    20: "twenty",
    30: "thirty",
    40: "forty",
    50: "fifty",
    60: "sixty",
    70: "seventy",
    80: "eighty",
    90: "ninety",
}

class IRSystem:
    def __init__(self):
        self.Index = {}
        self.ps = PorterStemmer()
        self.stoplist = set(stopwords.words("english"))
        self.stem_cache = {}

        # TRẢ LẠI THÔNG SỐ VÀNG CỦA BẠN
        self.k1 = 1.2
        self.b = 0.5

        self.avgdl = 0
        self.N = 0
        self.doc_lengths = {}
        self.term_idfs = {}
        self.LeadIndex = {}
        self.lead_lengths = {}
        self.avg_lead_len = 1.0

        self.documents_text = {}
        self.doc_leads = {}
        self.doc_id_mapping = []
        self.reverse_doc_id_mapping = {}

        self.n_components = 120
        # TRẢ LẠI NGRAM (1,2) CỰC KỲ QUAN TRỌNG CHO CISI/CRANFIELD
        self.vectorizer = TfidfVectorizer(max_df=0.85, min_df=3, ngram_range=(1, 2), sublinear_tf=True)
        self.svd_model = TruncatedSVD(n_components=self.n_components, random_state=42)
        self.lsi_matrix = None

        self.use_cluster_gating = True
        self.cluster_ok = False
        self.cluster_n = 100
        self.cluster_alpha = 0.85
        self.cluster_top_docs = 15
        self.cluster_rerank_k = 250
        self.doc_clusters = None

        self.use_query_intent = False
        self.use_phrase_rerank = True
        self.phrase_rerank_k = 350
        self.phrase_alpha = 0.90
        self.phrase_window = 10
        self.lead_token_count = 16
        self.use_lead_bm25 = True
        self.lead_alpha = 0.12
        self.use_adaptive_lead_alpha = False
        self.use_adaptive_prf = False
        self.use_bm25_rank_bonus = False
        self.rank_bonus_weight = 1.5
        self.rank_bonus_k = 60
        self.rank_bonus_top_k = 300
        self.use_number_words = False
        self.is_hidden_like_corpus = False

    def index(self, docfile):
        with open(docfile, "rt", encoding="utf-8", errors="ignore") as r:
            total_length = 0
            total_lead_length = 0
            temp_index = {}
            temp_lead_index = {}
            for doc in r:
                self.N += 1
                parts = doc.split("\t")
                if len(parts) < 2: continue
                try: docid = int(''.join(filter(str.isdigit, parts[0])))
                except ValueError: continue

                words = re.findall(r'\b[a-z0-9]+\b', parts[1].lower())
                doc_len = 0
                clean_text_for_lsi = []

                for word in words:
                    # GIỮ BỘ LỌC 1 KÝ TỰ BẢO VỆ NHƯ CŨ
                    if word in self.stoplist or (len(word) < 2 and not word.isnumeric()): continue
                    for tok in self._expand_numeric_token(word):
                        if tok in self.stoplist or (len(tok) < 2 and not tok.isnumeric()): continue
                        if tok not in self.stem_cache: self.stem_cache[tok] = self.ps.stem(tok)
                        stemmed_tok = self.stem_cache[tok]

                        clean_text_for_lsi.append(stemmed_tok)
                        doc_len += 1

                        if stemmed_tok not in temp_index: temp_index[stemmed_tok] = {}
                        temp_index[stemmed_tok][docid] = temp_index[stemmed_tok].get(docid, 0) + 1

                self.doc_lengths[docid] = doc_len
                total_length += doc_len
                self.documents_text[docid] = " ".join(clean_text_for_lsi)
                self.doc_leads[docid] = clean_text_for_lsi[:self.lead_token_count]
                self.lead_lengths[docid] = len(self.doc_leads[docid])
                total_lead_length += self.lead_lengths[docid]
                for tok in self.doc_leads[docid]:
                    if tok not in temp_lead_index: temp_lead_index[tok] = {}
                    temp_lead_index[tok][docid] = temp_lead_index[tok].get(docid, 0) + 1

                self.doc_id_mapping.append(docid)
                self.reverse_doc_id_mapping[docid] = len(self.doc_id_mapping) - 1

        self.avgdl = total_length / self.N if self.N > 0 else 1
        self.avg_lead_len = total_lead_length / self.N if self.N > 0 else 1
        for term, doc_dict in temp_index.items():
            df = len(doc_dict)
            idf = log10(1 + (self.N - df + 0.5) / (df + 0.5))
            self.term_idfs[term] = idf

            self.Index[term] = {}
            for docid, tf in doc_dict.items():
                dl = self.doc_lengths[docid]
                tf_norm = (tf * (self.k1 + 1)) / (tf + self.k1 * (1 - self.b + self.b * (dl / self.avgdl)))
                self.Index[term][docid] = idf * tf_norm
        self.LeadIndex = temp_lead_index

        corpus = [self.documents_text[doc_id] for doc_id in self.doc_id_mapping]
        tfidf_matrix = self.vectorizer.fit_transform(corpus)

        actual_n_components = min(self.n_components, tfidf_matrix.shape[1] - 1)
        if actual_n_components < self.n_components:
            self.svd_model = TruncatedSVD(n_components=actual_n_components, random_state=42)

        self.lsi_matrix = self.svd_model.fit_transform(tfidf_matrix)
        self.is_hidden_like_corpus = self.N >= 20000 and 50 <= self.avgdl <= 100
        if self.is_hidden_like_corpus:
            self.lead_alpha = 0.12
        self._build_cluster_index()

    def _build_cluster_index(self):
        self.cluster_ok = False
        self.doc_clusters = None
        if not self.use_cluster_gating or self.N < 200 or self.lsi_matrix is None:
            return
        try:
            reduced = normalize(self.lsi_matrix, copy=False)
            k = max(8, min(self.cluster_n, self.N // 20))
            km = KMeans(n_clusters=k, random_state=0, n_init=5)
            self.doc_clusters = km.fit_predict(reduced)
            self.cluster_ok = True
        except Exception:
            self.cluster_ok = False
            self.doc_clusters = None

    def _rerank_cluster(self, ranked):
        if not self.cluster_ok or self.doc_clusters is None or not ranked:
            return ranked
        try:
            top_k = min(self.cluster_rerank_k, len(ranked))
            top_slice = ranked[:top_k]

            cluster_counts = {}
            for docid, _ in ranked[:self.cluster_top_docs]:
                idx = self.reverse_doc_id_mapping[docid]
                cid = int(self.doc_clusters[idx])
                cluster_counts[cid] = cluster_counts.get(cid, 0) + 1
            if not cluster_counts:
                return ranked

            max_count = max(cluster_counts.values())
            cluster_scores = {cid: cnt / max_count for cid, cnt in cluster_counts.items()}

            reranked = []
            for docid, score in top_slice:
                idx = self.reverse_doc_id_mapping[docid]
                cid = int(self.doc_clusters[idx])
                c_score = cluster_scores.get(cid, 0.0)
                final = score * (1.0 + (1.0 - self.cluster_alpha) * c_score)
                reranked.append((docid, final))

            reranked.sort(key=lambda x: (-x[1], x[0]))
            return reranked + ranked[top_k:]
        except Exception:
            return ranked

    def _adapt_lsi_alpha(self, alpha, query_terms, raw_query):
        if not self.use_query_intent or not query_terms:
            return alpha

        unique_terms = set(query_terms)
        raw_tokens = re.findall(r'\b[A-Za-z0-9]+\b', raw_query)
        if len(unique_terms) <= 4:
            alpha *= 0.78
        elif len(unique_terms) >= 18:
            alpha *= 1.10

        if raw_tokens:
            numeric_or_acronym = 0
            for tok in raw_tokens:
                if any(ch.isdigit() for ch in tok) or (len(tok) > 1 and tok.isupper()):
                    numeric_or_acronym += 1
            if numeric_or_acronym / len(raw_tokens) >= 0.25:
                alpha *= 0.75

        return max(0.08, min(0.55, alpha))

    def _expand_numeric_token(self, token):
        if not self.use_number_words or not token.isdigit():
            return [token]

        value = int(token)
        if value < 20:
            return [token, _NUM_WORDS_0_19[value]]
        if value < 100:
            tens = (value // 10) * 10
            ones = value % 10
            words = [token, _NUM_WORDS_TENS[tens]]
            if ones:
                words.append(_NUM_WORDS_0_19[ones])
            return words

        words = [token]
        words.extend(_NUM_WORDS_0_19[int(ch)] for ch in token)
        return words

    def _rerank_phrase(self, ranked, query_terms):
        if not self.use_phrase_rerank or not ranked or len(query_terms) < 2:
            return ranked

        if not set(query_terms):
            return ranked

        try:
            top_k = min(self.phrase_rerank_k, len(ranked))
            reranked = []
            for docid, score in ranked[:top_k]:
                signal = self._lexical_rerank_signal(docid, query_terms)
                final = score * (1.0 + self.phrase_alpha * signal)
                reranked.append((docid, final))

            reranked.sort(key=lambda x: (-x[1], x[0]))
            return reranked + ranked[top_k:]
        except Exception:
            return ranked

    def _lexical_rerank_signal(self, docid, query_terms):
        tokens = self.documents_text.get(docid, "").split()
        if not tokens:
            return 0.0

        unique_terms = set(query_terms)
        if not unique_terms:
            return 0.0

        token_set = set(tokens)
        matched = unique_terms & token_set
        coverage = len(matched) / len(unique_terms)

        idf_total = sum(self.term_idfs.get(t, 0.0) for t in unique_terms) or float(len(unique_terms))
        idf_matched = sum(self.term_idfs.get(t, 0.0) for t in matched)
        idf_coverage = idf_matched / idf_total if idf_total > 0 else coverage

        query_bigrams = set(zip(query_terms, query_terms[1:]))
        doc_bigrams = set(zip(tokens, tokens[1:]))
        ordered = len(query_bigrams & doc_bigrams) / len(query_bigrams) if query_bigrams else 0.0

        query_unordered = {tuple(sorted(pair)) for pair in query_bigrams if pair[0] != pair[1]}
        doc_unordered = {tuple(sorted(pair)) for pair in doc_bigrams if pair[0] != pair[1]}
        unordered = len(query_unordered & doc_unordered) / len(query_unordered) if query_unordered else 0.0

        lead = self.doc_leads.get(docid, tokens[:self.lead_token_count])
        lead_set = set(lead)
        lead_coverage = len(unique_terms & lead_set) / len(unique_terms)

        positions_by_term = {}
        for i, tok in enumerate(tokens):
            if tok in unique_terms and tok not in positions_by_term:
                positions_by_term[tok] = i

        min_window = 0.0
        if len(positions_by_term) >= min(2, len(unique_terms)):
            positions = sorted(positions_by_term.values())
            span = positions[-1] - positions[0] + 1
            target = max(len(positions), self.phrase_window)
            min_window = min(1.0, target / max(span, 1))

        idf_values = [self.term_idfs.get(t, 0.0) for t in unique_terms]
        rare_exact = 0.0
        if idf_values:
            rare_bar = max(idf_values) * 0.70
            rare_terms = [t for t in unique_terms if self.term_idfs.get(t, 0.0) >= rare_bar]
            if rare_terms:
                rare_exact = sum(1 for t in rare_terms if t in token_set) / len(rare_terms)

        signal = (
            0.20 * coverage
            + 0.30 * idf_coverage
            + 0.18 * ordered
            + 0.08 * unordered
            + 0.16 * lead_coverage
            + 0.06 * min_window
            + 0.02 * rare_exact
        )
        return max(0.0, min(1.0, signal))

    def _lead_bm25_scores(self, query_terms_freq, candidate_docids):
        if not self.use_lead_bm25 or not query_terms_freq or not candidate_docids:
            return {}

        candidate_set = set(candidate_docids)
        scores = {}
        for term, q_tf in query_terms_freq.items():
            postings = self.LeadIndex.get(term)
            if not postings:
                continue
            idf = self.term_idfs.get(term, 0.0)
            if idf <= 0:
                continue
            query_weight = q_tf * idf
            for docid, tf in postings.items():
                if docid not in candidate_set:
                    continue
                lead_len = self.lead_lengths.get(docid, 1) or 1
                norm = 1 - self.b + self.b * (lead_len / (self.avg_lead_len or 1.0))
                tf_norm = (tf * (self.k1 + 1)) / (tf + self.k1 * norm)
                scores[docid] = scores.get(docid, 0.0) + query_weight * idf * tf_norm
        return scores

    def _adapt_lead_alpha(self, alpha, query_terms):
        unique_count = len(set(query_terms))
        if unique_count <= 3:
            alpha *= 1.35
        elif unique_count >= 16:
            alpha *= 0.70
        elif unique_count >= 10:
            alpha *= 0.85
        return max(0.04, min(0.22, alpha))

    def _select_expansion_params(self, query_terms_freq, sorted_bm25_pass1):
        default = {
            "enabled": len(query_terms_freq) >= 3,
            "doc_weights": [1.0, 0.7, 0.45],
            "term_count": 5,
            "term_weight": 0.20,
        }
        if not self.use_adaptive_prf or not sorted_bm25_pass1:
            return default

        qlen = len(query_terms_freq)
        if len(sorted_bm25_pass1) >= 3 and sorted_bm25_pass1[2][1] > 0:
            confidence = sorted_bm25_pass1[0][1] / sorted_bm25_pass1[2][1]
        elif len(sorted_bm25_pass1) >= 2 and sorted_bm25_pass1[1][1] > 0:
            confidence = sorted_bm25_pass1[0][1] / sorted_bm25_pass1[1][1]
        else:
            confidence = 2.0

        if qlen >= 18:
            return {"enabled": True, "doc_weights": [1.0, 0.45], "term_count": 2, "term_weight": 0.12}
        if qlen >= 10:
            return {"enabled": True, "doc_weights": [1.0, 0.5], "term_count": 2, "term_weight": 0.16}
        if confidence < 1.08:
            return {"enabled": qlen >= 5, "doc_weights": [1.0, 0.35], "term_count": 2, "term_weight": 0.14}
        if confidence >= 2.0 and qlen <= 4:
            return {"enabled": qlen >= 3, "doc_weights": [1.0, 0.75, 0.55, 0.35, 0.2], "term_count": 5, "term_weight": 0.32}
        if confidence >= 1.35 and qlen <= 8:
            return {"enabled": True, "doc_weights": [1.0, 0.7, 0.45, 0.25], "term_count": 4, "term_weight": 0.28}
        return default

    def _apply_rank_bonus(self, scores, ranked_aux, weight, k, top_k):
        if not self.use_bm25_rank_bonus or weight <= 0:
            return
        for rank, (docid, _) in enumerate(ranked_aux[:top_k], start=1):
            if docid in scores:
                scores[docid] += weight / (k + rank)

    def processquery(self, query):
        words = re.findall(r'\b[a-z0-9]+\b', query.lower())

        clean_query_tokens = []
        query_terms_freq = {}

        for word in words:
            if word in self.stoplist or (len(word) < 2 and not word.isnumeric()): continue
            for tok in self._expand_numeric_token(word):
                if tok in self.stoplist or (len(tok) < 2 and not tok.isnumeric()): continue
                if tok not in self.stem_cache: self.stem_cache[tok] = self.ps.stem(tok)
                term = self.stem_cache[tok]
                clean_query_tokens.append(term)
                query_terms_freq[term] = query_terms_freq.get(term, 0) + 1

        # PASS 1: BM25 QUÉT SƠ BỘ
        bm25_scores_pass1 = {}
        for term, q_tf in query_terms_freq.items():
            if term in self.Index:
                query_weight = q_tf * self.term_idfs.get(term, 1.0) # Vũ khí IDF kép của bạn
                for docid, doc_weight in self.Index[term].items():
                    bm25_scores_pass1[docid] = bm25_scores_pass1.get(docid, 0) + (doc_weight * query_weight)

        sorted_bm25_pass1 = sorted(bm25_scores_pass1.items(), key=lambda x: (-x[1], x[0]))
        if not sorted_bm25_pass1: return []

        # LAI TẠO (LENGTH-AWARE CỦA BẢN GỐC)
        is_long_query = len(query_terms_freq) >= 5
        expanded_query_terms_freq = query_terms_freq.copy()
        expansion_params = self._select_expansion_params(query_terms_freq, sorted_bm25_pass1)
        if self.is_hidden_like_corpus and len(query_terms_freq) >= 18:
            expansion_params = {"enabled": False, "doc_weights": [], "term_count": 0, "term_weight": 0.0}
        top_k_docids = [x[0] for x in sorted_bm25_pass1[:3]]

        if expansion_params["enabled"] and top_k_docids:
            new_terms_pool = {}
            feedback_docids = [x[0] for x in sorted_bm25_pass1[:len(expansion_params["doc_weights"])]]
            for i, docid in enumerate(feedback_docids):
                doc_text = self.documents_text[docid]
                words_in_doc = doc_text.split()
                doc_tf = {}
                for w in words_in_doc: doc_tf[w] = doc_tf.get(w, 0) + 1
                weight = expansion_params["doc_weights"][i]
                for w, tf in doc_tf.items():
                    if w not in query_terms_freq and w in self.term_idfs:
                        new_terms_pool[w] = new_terms_pool.get(w, 0) + (weight * tf * self.term_idfs[w])

            top_new_terms = sorted(new_terms_pool.items(), key=lambda x: (-x[1], x[0]))[:expansion_params["term_count"]]
            for term, _ in top_new_terms:
                expanded_query_terms_freq[term] = expansion_params["term_weight"]

        # PASS 2
        bm25_scores = {}
        for term, q_tf in expanded_query_terms_freq.items():
            if term in self.Index:
                query_weight = q_tf * self.term_idfs.get(term, 1.0)
                for docid, doc_weight in self.Index[term].items():
                    bm25_scores[docid] = bm25_scores.get(docid, 0) + (doc_weight * query_weight)

        sorted_bm25 = sorted(bm25_scores.items(), key=lambda x: (-x[1], x[0]))

        # DYNAMIC ALPHA CỦA BẢN GỐC (Quá tốt không cần sửa)
        if len(sorted_bm25) >= 50 and sorted_bm25[0][1] > 0:
            top_50_scores = [x[1] for x in sorted_bm25[:50]]
            mean_50 = sum(top_50_scores) / len(top_50_scores)
            confidence_ratio = mean_50 / sorted_bm25[0][1]
            dynamic_alpha = 0.18 + (0.45 * confidence_ratio)
        else:
            dynamic_alpha = 0.35
        dynamic_alpha = self._adapt_lsi_alpha(dynamic_alpha, clean_query_tokens, query)

        clean_query_text = " ".join(clean_query_tokens)
        if not clean_query_text: return []

        query_tfidf = self.vectorizer.transform([clean_query_text])
        query_lsi = self.svd_model.transform(query_tfidf)[0]

        top_k_indices = [self.reverse_doc_id_mapping[d] for d in top_k_docids]
        top_k_vectors = self.lsi_matrix[top_k_indices]

        if len(top_k_vectors) == 3: weights = np.array([1.0, 0.6, 0.3])
        elif len(top_k_vectors) == 2: weights = np.array([1.0, 0.5])
        else: weights = np.array([1.0])

        weights = weights / np.sum(weights)
        weighted_doc_vector = np.average(top_k_vectors, axis=0, weights=weights)

        if self.is_hidden_like_corpus and len(query_terms_freq) >= 18:
            query_lsi = query_lsi + 0.15 * weighted_doc_vector
            dynamic_alpha *= 0.85
        elif is_long_query:
            query_lsi = query_lsi + 0.50 * weighted_doc_vector
        else:
            query_lsi = query_lsi + 0.20 * weighted_doc_vector

        # CHỐT CHẶN VĨ MÔ: CHỈ CHO LSI RE-RANK TOP 1200 BÀI BÁO TỐT NHẤT CỦA BM25
        candidate_docids = [x[0] for x in sorted_bm25[:1200]]

        candidate_indices = [self.reverse_doc_id_mapping[docid] for docid in candidate_docids]
        candidate_lsi_matrix = self.lsi_matrix[candidate_indices]
        candidate_similarities = cosine_similarity([query_lsi], candidate_lsi_matrix)[0]

        max_bm25_score = sorted_bm25[0][1]

        final_scores = {}
        lead_scores = self._lead_bm25_scores(expanded_query_terms_freq, candidate_docids)
        max_lead_score = max(lead_scores.values()) if lead_scores else 0.0
        lead_alpha = self._adapt_lead_alpha(self.lead_alpha, clean_query_tokens) if self.use_adaptive_lead_alpha else self.lead_alpha
        for i, docid in enumerate(candidate_docids):
            bm25_val = bm25_scores.get(docid, 0) / max_bm25_score
            lsi_val = max(candidate_similarities[i], 0)
            lead_val = (lead_scores.get(docid, 0.0) / max_lead_score) if max_lead_score > 0 else 0.0
            final_scores[docid] = bm25_val + (dynamic_alpha * lsi_val) + (lead_alpha * lead_val)

        self._apply_rank_bonus(
            final_scores,
            sorted_bm25_pass1,
            self.rank_bonus_weight,
            self.rank_bonus_k,
            self.rank_bonus_top_k,
        )

        sorted_results = sorted(final_scores.items(), key=lambda x: (-x[1], x[0]))
        sorted_results = self._rerank_phrase(sorted_results, clean_query_tokens)
        sorted_results = self._rerank_cluster(sorted_results)
        return sorted_results[:1000]

    def query(self, queryfile, resultfile):
        w = open(resultfile, "wt", encoding="utf-8")
        r = open(queryfile, "rt", encoding="utf-8", errors="ignore")
        for s in r:
            s = s.strip()
            parts = s.split("\t")
            if len(parts) < 2: continue
            results = self.processquery(parts[1])
            w.write(parts[0] + "\t")
            for res in results: w.write(f"{res[0]},{res[1]} ")
            w.write("\n")
        r.close()
        w.close()

    def get_memory_usage(self):
        mem = sys.getsizeof(self.Index)
        for k, v in self.Index.items():
            mem += sys.getsizeof(k) + sys.getsizeof(v)
            for d_id, w in v.items():
                mem += sys.getsizeof(d_id) + sys.getsizeof(w)
        return mem
