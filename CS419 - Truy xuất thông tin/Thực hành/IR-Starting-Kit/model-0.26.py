import re
from collections import Counter, defaultdict
from math import log
from nltk.stem import PorterStemmer
from nltk.stem import WordNetLemmatizer

# Hardcode 179 stopwords chuẩn
STOPWORDS = {
    "i", "me", "my", "myself", "we", "our", "ours", "ourselves", "you", "your", "yours", 
    "yourself", "yourselves", "he", "him", "his", "himself", "she", "her", "hers", "herself", 
    "it", "its", "itself", "they", "them", "their", "theirs", "themselves", "what", "which", 
    "who", "whom", "this", "that", "these", "those", "am", "is", "are", "was", "were", "be", 
    "been", "being", "have", "has", "had", "having", "do", "does", "did", "doing", "a", "an", 
    "the", "and", "but", "if", "or", "because", "as", "until", "while", "of", "at", "by", 
    "for", "with", "about", "against", "between", "into", "through", "during", "before", 
    "after", "above", "below", "to", "from", "up", "down", "in", "out", "on", "off", "over", 
    "under", "again", "further", "then", "once", "here", "there", "when", "where", "why", 
    "how", "all", "any", "both", "each", "few", "more", "most", "other", "some", "such", 
    "no", "nor", "not", "only", "own", "same", "so", "than", "too", "very", "s", "t", "can", 
    "will", "just", "don", "should", "now", "d", "ll", "m", "o", "re", "ve", "y", "ain", 
    "aren", "couldn", "didn", "doesn", "hadn", "hasn", "haven", "isn", "ma", "mightn", 
    "mustn", "needn", "shan", "shouldn", "wasn", "weren", "won", "wouldn"
}

class IRSystem:
    def __init__(self):
        self.Index = {} 
        self.doc_norm = {} 
        self.doc_lengths = {}
        self.doc_tokens = {} # Lưu lại tokens của doc để chạy RM3
        self.ps = PorterStemmer()
        self.lemmatizer = WordNetLemmatizer()
        self._lemmatizer_ready = True

        # Các từ có tần suất cao trong miền Cranfield nhưng ít mang tính phân biệt.
        self.custom_stopwords = {
            "research", "paper", "result", "results", "method", "methods",
            "analysis", "study", "work", "problem", "problems", "data",
            "report", "reports", "investigation", "investigations"
        }
        # Default profile = Section 7 "4_combined"
        self.use_lemmatization = True
        self.use_bigrams = False
        self.use_custom_stopwords = True
        self.use_short_query_boost = True
        
        # --- THAM SỐ SOTA ---
        # BM25+ Parameters
        self.k1 = 1.2
        self.b = 0.75
        self.delta = 1.0  # Chìa khóa của BM25+
        
        # RM3 (Relevance Model 3) Parameters
        self.use_rm3 = True
        self.rm3_top_docs = 3     # Lấy 3 doc tốt nhất để học từ vựng
        self.rm3_top_terms = 10   # Chọn 10 từ vựng cốt lõi nhất
        self.rm3_alpha = 0.75     # Giữ 75% trọng số câu gốc, 25% cho từ vựng mới
        self.rm3_blend_lambda = 0.35  # Blend điểm pass-1 và pass-2 để giảm query drift
        
        # --- APPROACH 2 FEATURES ---
        # Default theo kết quả fixed-method gần nhất: hybrid_07 (best MAP)
        self.use_hybrid_search = True
        self.hybrid_lambda = 0.7  # 0.7 for BM25, 0.3 for cosine

        # Context-Aware Query Expansion (giữ tắt để bám đúng profile hybrid_07)
        self.use_context_aware_expansion = False  # Only expand short/ambiguous queries
        self.expansion_threshold_len = 3  # Expand only if query <= 3 terms
        
        # TF-IDF vectors for cosine similarity (populated during index)
        self.doc_tfidf_vectors = {}  # {docid: {term: tfidf_weight}}
        self.vocab_idf = {}  # {term: idf} for TF-IDF

    def _normalize_token(self, token):
        if self.use_lemmatization and self._lemmatizer_ready:
            try:
                lemma = self.lemmatizer.lemmatize(token)
                return self.lemmatizer.lemmatize(lemma, pos="v")
            except LookupError:
                # Fallback về stemming nếu thiếu wordnet trong môi trường.
                self._lemmatizer_ready = False
        return self.ps.stem(token)

    def _preprocess(self, text):
        raw_tokens = re.findall(r'\b[a-z0-9]+\b', text.lower())
        unigrams = []
        for t in raw_tokens:
            if t.isdigit() or t in STOPWORDS:
                continue
            if self.use_custom_stopwords and t in self.custom_stopwords:
                continue

            normalized = self._normalize_token(t)
            if not normalized:
                continue
            if normalized in STOPWORDS:
                continue
            if self.use_custom_stopwords and normalized in self.custom_stopwords:
                continue
            unigrams.append(normalized)

        if not self.use_bigrams or len(unigrams) < 2:
            return unigrams

        bigrams = [f"{unigrams[i]}_{unigrams[i + 1]}" for i in range(len(unigrams) - 1)]
        return unigrams + bigrams

    def _build_query_weights(self, q_tokens):
        q_counts = Counter(q_tokens)
        sum_q = sum(q_counts.values())
        if sum_q == 0:
            return {}

        query_weights = {t: count / sum_q for t, count in q_counts.items()}

        # Query quá ngắn dễ thiếu ngữ cảnh: boost nhẹ các term hiếm theo IDF.
        lexical_terms = [t for t in q_counts if "_" not in t]
        if self.use_short_query_boost and len(lexical_terms) <= 2:
            idf_values = [self.Index[t][0] for t in lexical_terms if t in self.Index]
            if idf_values:
                avg_idf = sum(idf_values) / len(idf_values)
                if avg_idf > 0:
                    for term in lexical_terms:
                        if term in self.Index:
                            term_idf = self.Index[term][0]
                            boost = 1.0 + min(0.5, term_idf / (2.0 * avg_idf))
                            query_weights[term] *= boost

                    total = sum(query_weights.values())
                    if total > 0:
                        for term in query_weights:
                            query_weights[term] /= total

        return query_weights

    def index(self, docfile):
        term_doc_tf = defaultdict(list)
        total_length = 0
        num_docs = 0

        with open(docfile, "rt", encoding="utf-8") as f:
            for line in f:
                parts = line.strip().split("\t", 1)
                if len(parts) != 2: 
                    continue
                try:
                    docid = int(parts[0])
                except ValueError:
                    continue

                tokens = self._preprocess(parts[1])
                length = len(tokens)
                if length == 0: 
                    continue
                
                counts = Counter(tokens)
                self.doc_lengths[docid] = length
                self.doc_tokens[docid] = counts # Lưu lại để làm RM3
                
                total_length += length
                num_docs += 1
                
                for term, tf in counts.items():
                    term_doc_tf[term].append((docid, tf))

        if num_docs == 0: 
            return
            
        avgdl = total_length / num_docs

        for docid, length in self.doc_lengths.items():
            self.doc_norm[docid] = self.k1 * (1.0 - self.b + self.b * (length / avgdl))

        for term, postings in term_doc_tf.items():
            df = len(postings)
            idf = log((num_docs - df + 0.5) / (df + 0.5) + 1.0)
            self.Index[term] = (idf, postings)
            self.vocab_idf[term] = idf  # Store for TF-IDF vectors
            
        # Build TF-IDF document vectors for hybrid search
        if self.use_hybrid_search:
            self._build_tfidf_vectors(num_docs)
            
        del term_doc_tf # Dọn dẹp RAM
    
    def _build_tfidf_vectors(self, num_docs):
        """Build normalized TF-IDF vectors for all documents (for cosine similarity)"""
        for docid, token_counts in self.doc_tokens.items():
            vec = {}
            for term, tf in token_counts.items():
                if term in self.vocab_idf:
                    # TF-IDF = (1 + log(tf)) * IDF
                    tfidf = (1 + log(tf)) * self.vocab_idf[term]
                    vec[term] = tfidf
            
            # L2 normalization
            norm = sum(w**2 for w in vec.values()) ** 0.5
            if norm > 0:
                vec = {t: w/norm for t, w in vec.items()}
            
            self.doc_tfidf_vectors[docid] = vec

    def _get_scores(self, query_weights):
        # Hàm tính điểm BM25+ (Nhận đầu vào là dictionary {term: weight})
        scores = defaultdict(float)
        k1_plus_1 = self.k1 + 1.0
        
        for term, q_weight in query_weights.items():
            if term not in self.Index or q_weight <= 0: 
                continue
            
            idf, postings = self.Index[term]
            term_base_weight = idf * q_weight 
            
            for docid, tf in postings:
                # CÔNG THỨC BM25+ (Cộng thêm self.delta)
                tf_part = ((tf * k1_plus_1) / (tf + self.doc_norm[docid])) + self.delta
                scores[docid] += term_base_weight * tf_part
                
        return scores
    
    def _cosine_similarity(self, q_vector, candidates=None):
        """
        Compute cosine similarity between query vector and documents.
        If candidates is provided, only score those documents (for efficiency).
        """
        if not self.doc_tfidf_vectors:
            return {}
        
        # Build query TF-IDF vector
        q_tfidf = {}
        for term, weight in q_vector.items():
            if term in self.vocab_idf:
                q_tfidf[term] = weight * self.vocab_idf[term]
        
        # L2 normalization
        q_norm = sum(w**2 for w in q_tfidf.values()) ** 0.5
        if q_norm > 0:
            q_tfidf = {t: w/q_norm for t, w in q_tfidf.items()}
        
        # Compute cosine with documents
        cosine_scores = {}
        docs_to_score = candidates if candidates else self.doc_tfidf_vectors.keys()
        
        for docid in docs_to_score:
            if docid not in self.doc_tfidf_vectors:
                continue
            
            d_vec = self.doc_tfidf_vectors[docid]
            
            # Dot product (both vectors are normalized)
            similarity = sum(q_tfidf.get(t, 0) * d_vec.get(t, 0) for t in set(q_tfidf) | set(d_vec))
            cosine_scores[docid] = similarity
        
        return cosine_scores
    
    def _hybrid_fusion(self, bm25_scores, cosine_scores):
        """
        Fuse BM25 and cosine scores with normalization.
        Returns combined scores.
        """
        # Normalize BM25 scores to [0, 1]
        if bm25_scores:
            bm25_min = min(bm25_scores.values())
            bm25_max = max(bm25_scores.values())
            if bm25_max > bm25_min:
                bm25_norm = {d: (s - bm25_min) / (bm25_max - bm25_min) 
                            for d, s in bm25_scores.items()}
            else:
                bm25_norm = {d: 1.0 for d in bm25_scores}
        else:
            bm25_norm = {}
        
        # Cosine scores are already in [0, 1]
        
        # Hybrid fusion
        hybrid_scores = {}
        all_docs = set(bm25_norm.keys()) | set(cosine_scores.keys())
        
        for docid in all_docs:
            hybrid_scores[docid] = (
                self.hybrid_lambda * bm25_norm.get(docid, 0.0) +
                (1 - self.hybrid_lambda) * cosine_scores.get(docid, 0.0)
            )
        
        return hybrid_scores

    def processquery(self, query_text):
        q_tokens = self._preprocess(query_text)
        if not q_tokens: 
            return []

        # Chuyển đổi truy vấn thành phân phối xác suất
        original_q_probs = self._build_query_weights(q_tokens)
        if not original_q_probs:
            return []

        # APPROACH 2: Context-aware expansion
        # Only expand if query is short (<=3 terms)
        should_expand = self.use_rm3
        if self.use_context_aware_expansion:
            lexical_terms = [t for t in q_tokens if "_" not in t]
            if len(lexical_terms) > self.expansion_threshold_len:
                # Query is long enough, skip RM3 expansion
                should_expand = False

        # PASS 1: Truy vấn ban đầu bằng BM25+
        scores = self._get_scores(original_q_probs)
        
        # Branch: RM3 enabled or not
        if not should_expand or not scores:
            # No RM3: Check if hybrid search is enabled
            if self.use_hybrid_search and scores:
                # Compute cosine on top candidates
                top_candidates = sorted(scores.items(), key=lambda x: -x[1])[:1000]
                candidate_ids = [docid for docid, _ in top_candidates]
                
                q_vector = self._build_query_weights(q_tokens)
                cosine_scores = self._cosine_similarity(q_vector, candidates=candidate_ids)
                
                # Hybrid fusion
                scores = self._hybrid_fusion(scores, cosine_scores)
            
            return sorted(scores.items(), key=lambda x: (-x[1], x[0]))

        # PASS 2: Relevance Model 3 (RM3)
        top_docs = sorted(scores.items(), key=lambda x: -x[1])[:self.rm3_top_docs]
        score_sum = sum(max(s, 0.0) for _, s in top_docs)
        
        feedback_weights = defaultdict(float)
        
        # Khai thác từ vựng từ top tài liệu
        for docid, doc_score in top_docs:
            if score_sum > 0.0:
                doc_weight = max(doc_score, 0.0) / score_sum
            else:
                doc_weight = 1.0 / max(len(top_docs), 1)

            dl = self.doc_lengths[docid]
            for term, tf in self.doc_tokens[docid].items():
                if term in self.Index:
                    idf = self.Index[term][0]
                    # Chấm điểm từ vựng có trọng số theo độ tin cậy của tài liệu phản hồi.
                    feedback_weights[term] += doc_weight * (tf / dl) * idf
                    
        # Lấy top N từ khóa tốt nhất
        best_feedback = sorted(feedback_weights.items(), key=lambda x: -x[1])[:self.rm3_top_terms]
        sum_f = sum(w for _, w in best_feedback)
        
        # CÔNG THỨC BLEND RM3 (Trộn xác suất)
        expanded_q_probs = defaultdict(float)
        
        # 1. Bơm 75% máu (alpha) cho câu truy vấn gốc
        for t, prob in original_q_probs.items():
            expanded_q_probs[t] += self.rm3_alpha * prob
            
        # 2. Bơm 25% máu (1 - alpha) cho từ khóa mở rộng
        if sum_f > 0:
            for t, w in best_feedback:
                expanded_q_probs[t] += (1.0 - self.rm3_alpha) * (w / sum_f)

        # PASS 3: Truy vấn lần cuối với câu truy vấn đã được "tiến hóa"
        final_scores = self._get_scores(expanded_q_probs)

        # Blend điểm gốc + điểm mở rộng để tăng MAP nhưng vẫn giữ ổn định truy vấn ban đầu.
        lam = self.rm3_blend_lambda
        combined_scores = {}
        for docid in set(scores.keys()) | set(final_scores.keys()):
            combined_scores[docid] = (1.0 - lam) * scores.get(docid, 0.0) + lam * final_scores.get(docid, 0.0)
        
        # APPROACH 2: Hybrid Search (BM25 + Cosine)
        if self.use_hybrid_search:
            # Use combined_scores as BM25 input
            # Compute cosine only on candidates (top-1000 from BM25)
            top_candidates = sorted(combined_scores.items(), key=lambda x: -x[1])[:1000]
            candidate_ids = [docid for docid, _ in top_candidates]
            
            # Compute cosine scores
            q_vector = self._build_query_weights(q_tokens)  # Use original query
            cosine_scores = self._cosine_similarity(q_vector, candidates=candidate_ids)
            
            # Hybrid fusion
            combined_scores = self._hybrid_fusion(combined_scores, cosine_scores)

        return sorted(combined_scores.items(), key=lambda x: (-x[1], x[0]))

    def query(self, queryfile, resultfile):
        with open(queryfile, "rt", encoding="utf-8") as r, open(resultfile, "wt", encoding="utf-8") as w:
            for line in r:
                parts = line.strip().split("\t", 1)
                if not parts: 
                    continue
                
                qid = parts[0]
                query_text = parts[1] if len(parts) == 2 else ""
                
                results = self.processquery(query_text)
                
                if not results:
                    w.write(f"{qid}\t1,0.0\n")
                    continue
                
                res_str = " ".join(f"{docid},{score:.4f}" for docid, score in results)
                w.write(f"{qid}\t{res_str}\n")