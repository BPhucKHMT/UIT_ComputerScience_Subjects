import re
import hashlib
from collections import Counter, defaultdict
from math import log, sqrt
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
        self.collection_term_freq = defaultdict(int)
        self.total_collection_terms = 0
        self.ps = PorterStemmer()
        self.lemmatizer = WordNetLemmatizer()
        self._lemmatizer_ready = True
        
        # --- PART 2: NLTK STOPWORDS (Task 4) ---
        # Load stopwords from NLTK corpus (with fallback to hardcoded)
        try:
            from nltk.corpus import stopwords as nltk_stopwords
            self.stopwords = set(nltk_stopwords.words('english'))
        except (ImportError, LookupError):
            # Fallback to hardcoded STOPWORDS if NLTK corpus not available
            self.stopwords = STOPWORDS.copy()

        # Các từ có tần suất cao trong miền Cranfield nhưng ít mang tính phân biệt.
        self.custom_stopwords = {
            "research", "paper", "result", "results", "method", "methods",
            "analysis", "study", "work", "problem", "problems", "data",
            "report", "reports", "investigation", "investigations"
        }
        # Default profile = Approach 3 best local run (BM25F-enabled)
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
        self.rm3_top_terms = 8    # Chọn 8 từ vựng cốt lõi nhất (v11_aggressive)
        self.rm3_alpha = 0.45     # Trọng số query gốc (v11_aggressive)
        self.rm3_blend_lambda = 0.40  # Blend điểm pass-1 và pass-2 (v11_aggressive)
        
        # --- APPROACH 2 FEATURES ---
        # Default theo tuning gần nhất: hybrid_06 (best MAP local)
        self.use_hybrid_search = True
        self.hybrid_lambda = 0.6  # 0.6 for BM25, 0.4 for cosine

        # Context-Aware Query Expansion (giữ tắt để bám đúng profile hybrid_06)
        self.use_context_aware_expansion = False  # Only expand short/ambiguous queries
        self.expansion_threshold_len = 3  # Expand only if query <= 3 terms
        
        # TF-IDF vectors for cosine similarity (populated during index)
        self.doc_tfidf_vectors = {}  # {docid: {term: tfidf_weight}}
        self.vocab_idf = {}  # {term: idf} for TF-IDF
        
        # --- APPROACH 3: BM25F FIELD-WEIGHTED SCORING ---
        self.use_bm25f = True  # Enable by default (best local MAP@11 in Approach 3)
        self.bm25f_alpha = 0.5  # TUNED: Title weight 50% (was 0.4)

        # --- APPROACH 3: LSI (hash-based latent projection) ---
        self.use_lsi = False
        self.lsi_dimensions = 100
        self.lsi_doc_vectors = {}  # {docid: {dim: weight}}

        # --- APPROACH 3: Bo1 Query Expansion ---
        self.use_bo1 = False
        self.bo1_top_docs = 5
        self.bo1_top_terms = 10
        self.bo1_alpha = 0.75

        # --- APPROACH 3: Multi-stage Retrieval ---
        self.use_multi_stage = False
        self.stage1_top_k = 100
        self.stage2_lsi_lambda = 0.5

        # --- APPROACH 3: Sparse Optimization ---
        self.use_sparse_optimization = False
        self.sparse_max_postings = 2500
        self.sparse_candidate_k = 800
        
        # Field-specific indexes (populated when use_bm25f=True)
        self.Index_title = {}  # {term: (idf, [(docid, tf)])}
        self.Index_body = {}   # {term: (idf, [(docid, tf)])}
        self.doc_lengths_title = {}
        self.doc_lengths_body = {}
        self.doc_norm_title = {}
        self.doc_norm_body = {}
        self.doc_tokens_title = {}  # For RM3 if needed
        self.doc_tokens_body = {}   # For RM3 if needed
        
        # --- RRF (Reciprocal Rank Fusion) ---
        self.use_rrf = False  # Use RRF instead of score-based fusion
        self.rrf_k = 60  # RRF constant (standard from TREC)
        
        # --- Term Quality Filtering for RM3 (Approach 3, Task 5) ---
        self.use_term_filtering = False  # Apply quality filtering to expansion terms
        self.term_filter_threshold = 0.1  # Minimum weight threshold (not used in current implementation)
        
        # --- PART 2: PREPROCESSING ENHANCEMENTS (Task 1) ---
        self.use_corpus_term_filtering = False  # Filter terms by corpus frequency
        self.term_filter_min_freq = 1    # Minimum term frequency (default: keep all)
        self.term_filter_max_freq = 3000 # Maximum term frequency (remove ultra-common)
        self.term_statistics = {}  # Populated during indexing if use_corpus_term_filtering=True
        
        # --- PART 2: POS-AWARE LEMMATIZATION (Task 2) ---
        self.use_pos_tagging = False  # Use POS-aware lemmatization
        self._pos_tagger_ready = True  # Flag for POS tagger availability
        
        # --- PART 2: POS-FILTERED BIGRAMS (Task 3) ---
        self.use_pos_filtered_bigrams = False  # Filter bigrams by POS patterns
        self.bigram_pos_patterns = [('JJ', 'NN'), ('NN', 'NN')]  # Adjective-Noun, Noun-Noun
        
        # --- NOTEBOOK MODE: Use exact notebook preprocessing ---
        self.use_notebook_preprocessing = False  # When True, use exact notebook tokenize()
        self._notebook_stop_list = None  # Lazy-loaded

        # --- ABLATION 26/04/2026 TASK 5, 9 ---
        self.use_wordnet_expansion = False # Làm giảm MAP đáng kể (-2%)
        self.use_numeric_cleanup = True   # Tăng độ sạch đầu vào (+MAP nhẹ)

        
        # --- ENSEMBLE MODE: Combine multiple scoring methods ---
        self.use_ensemble = False  # Enable ensemble scoring
        self.ensemble_methods = ['bm25', 'tfidf', 'bm25plus']  # Methods to combine
        self.ensemble_weights = {'bm25': 0.4, 'tfidf': 0.3, 'bm25plus': 0.3}  # Weights for each method
        self.use_rrf_ensemble = True  # Use RRF instead of weighted sum

        # --- CLASSIFICATION RERANK ---
        # Ablation 26/04/2026: v4_feature_rerank — tắt sklearn SVC, giữ feature bonus.
        # Feature bonus (coverage/IDF/title match) robustness tốt hơn pseudo-class SVC.
        # Avg MAP@11 cross-dataset: 0.2889 (ngang v1_sklearn nhưng 2x nhanh, ít RAM).
        self.use_classification_rerank = True
        self.classification_top_k = 500
        self.classification_gamma = 0.0          # Không dùng class_compat (SVC off)
        self.classification_feature_gamma = 0.25 # Feature bonus: coverage/IDF/title match
        self.use_classification_prefilter = False # Không prefilter theo pseudo-class
        self.classification_prefilter_threshold = 0.35
        self.classification_prefilter_max_docs = 3500
        self.classification_prefilter_min_ratio = 0.35
        self.classification_prefilter_confidence = 0.55
        self.classification_num_classes = 8
        self.classification_min_doc_terms = 3
        self.pseudo_label_top_terms = 6
        self.doc_class_probs = {}
        self.class_term_centroids = {}

        # --- sklearn classification pipeline — DISABLED (ablation 26/04/2026) ---
        self.use_sklearn_classifier = False      # SVC overfit corpus distribution
        self.sklearn_calibration_cv = 3
        self.sklearn_classifier = None
        self.sklearn_classes = []
        self.sklearn_term_to_idx = {}
        self.sklearn_idx_to_term = []
        self.sklearn_class_centers = {}
        self.sklearn_extra_feature_count = 3

    def _get_wordnet_pos(self, penn_tag):
        """
        Map Penn Treebank POS tags to WordNet POS tags for lemmatization.
        
        Args:
            penn_tag: POS tag from nltk.pos_tag (e.g., 'NN', 'VBD', 'JJ')
        
        Returns:
            WordNet POS constant (NOUN, VERB, ADJ, ADV)
        """
        try:
            from nltk.corpus import wordnet
            
            if penn_tag.startswith('J'):
                return wordnet.ADJ
            elif penn_tag.startswith('V'):
                return wordnet.VERB
            elif penn_tag.startswith('N'):
                return wordnet.NOUN
            elif penn_tag.startswith('R'):
                return wordnet.ADV
            else:
                return wordnet.NOUN  # Default to noun
        except (ImportError, LookupError):
            self._pos_tagger_ready = False
            return None
    
    def _generate_pos_filtered_bigrams(self, lemmatized_tagged):
        """
        Generate bigrams filtered by POS patterns (e.g., JJ-NN, NN-NN).
        
        This reduces bigram noise from naive all-consecutive-pairs approach.
        Notebook analysis showed naive bigrams hurt performance (-6.3% MAP).
        POS filtering keeps only linguistically meaningful pairs.
        
        Args:
            lemmatized_tagged: List of (lemmatized_word, pos_tag) tuples
        
        Returns:
            List of bigram strings (e.g., ["boundary_layer", "pressure_distribution"])
        """
        bigrams = []
        
        for i in range(len(lemmatized_tagged) - 1):
            w1, t1 = lemmatized_tagged[i]
            w2, t2 = lemmatized_tagged[i + 1]
            
            # Skip if words are identical (noise)
            if w1 == w2:
                continue
            
            # Skip if either word is stopword (already filtered, but double-check)
            if w1 in self.stopwords or w2 in self.stopwords:
                continue
            
            # Check against allowed POS patterns
            for pattern in self.bigram_pos_patterns:
                if t1.startswith(pattern[0]) and t2.startswith(pattern[1]):
                    bigrams.append(f"{w1}_{w2}")
                    break  # Match found, don't check other patterns
        
        return bigrams
    
    def _notebook_tokenize(self, text):
        """
        EXACT tokenization from notebook ir-test.ipynb (achieves MAP@11 = 0.4111).
        
        Key differences from current _preprocess:
        1. Uses re.findall(r'[a-z0-9]+', text) - simpler regex
        2. Filters len(t) > 2 (not >= 2)
        3. Uses NLTK stopwords + 'must'
        4. POS tagging AFTER stopword removal
        5. POS-aware lemmatization
        6. POS-filtered bigrams: (JJ, NN), (NN, NN)
        """
        import re
        from collections import Counter
        from nltk import pos_tag
        from nltk.corpus import wordnet
        
        # Lazy-load notebook stop_list
        if self._notebook_stop_list is None:
            from nltk.corpus import stopwords
            self._notebook_stop_list = stopwords.words('english')
            self._notebook_stop_list.append('must')
        
        stop_list = self._notebook_stop_list
        
        # Step 1: Tokenize exactly like notebook
        text = text.lower()
        tokens = re.findall(r'[a-z0-9]+', text)
        tokens = [t for t in tokens if t not in stop_list and len(t) > 2]
        
        # Step 2: POS tagging (after stopword removal - notebook style)
        tagged = pos_tag(tokens)
        
        # Step 3: POS-aware lemmatization
        lemma = []
        for w, pos_tag_val in tagged:
            wn_pos = self._get_wordnet_pos(pos_tag_val)
            if wn_pos:
                lemma.append(self.lemmatizer.lemmatize(w, wn_pos))
            else:
                lemma.append(self.lemmatizer.lemmatize(w))
        
        lemma_tagged = list(zip(lemma, [pos for _, pos in tagged]))
        
        # Step 4: POS-filtered bigrams (JJ-NN, NN-NN)
        ngram_tokens = []
        pos_patterns = [('JJ', 'NN'), ('NN', 'NN')]
        
        for i in range(len(lemma_tagged) - 1):
            w1, t1 = lemma_tagged[i]
            w2, t2 = lemma_tagged[i + 1]
            
            # Skip if words are same or in stoplist
            if w1 == w2 or w1 in stop_list or w2 in stop_list:
                continue
            
            for pattern in pos_patterns:
                if t1.startswith(pattern[0]) and t2.startswith(pattern[1]):
                    ngram_tokens.append(f"{w1}_{w2}")
                    break
        
        return lemma + ngram_tokens
    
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
        """
        Preprocess text: tokenize, normalize, filter stopwords, optionally generate bigrams.
        Enhanced with POS-aware lemmatization (Task 2).
        """
        # NOTEBOOK MODE: Use exact notebook preprocessing
        if self.use_notebook_preprocessing:
            return self._notebook_tokenize(text)
        
        # 1. Normalize and tokenize
        text = text.lower()
        if getattr(self, 'use_numeric_cleanup', False):
            # Task 9: Numeric pattern cleanup
            text = re.sub(
                r'(\d+(?:\.\d+)?)\s*(deg|mach|ft|sec|in|mm|cm|km|mph|knot|psi|rpm|hz|ghz|mhz|kb|mb|gb)',
                r'\1_\2', text, flags=re.IGNORECASE
            )
            # Remove isolated 1-2 digit numbers that add noise
            # Only remove if standalone (not part of alphanumeric)
            # Actually, `\b...` is okay, but we shouldn't touch existing code if flag is false.
            text = re.sub(r'\b\d{1,2}\b', '', text)
        else:
            text = re.sub(r'(\d+)\s+(deg|mach|ft|sec|in)', r'\1_\2', text)
            
        raw_tokens = re.findall(r'\b[a-z0-9_]+\b', text)
        
        # 2. POS tagging FIRST (before stopword removal) for better context
        if self.use_pos_tagging and self._pos_tagger_ready:
            try:
                from nltk import pos_tag
                # Tag ALL tokens (including stopwords) for context
                tagged_all = pos_tag(raw_tokens)
            except (ImportError, LookupError):
                self._pos_tagger_ready = False
                tagged_all = [(t, 'NN') for t in raw_tokens]  # Fallback
        else:
            tagged_all = [(t, 'NN') for t in raw_tokens]  # Default POS
        
        # 3. Filter stopwords and digits WHILE keeping POS tags aligned
        tagged_tokens = []
        for word, pos_tag_val in tagged_all:
            if (word.isdigit() and len(word) < 3) or word in self.stopwords:
                continue
            if len(word) >= 2:
                tagged_tokens.append((word, pos_tag_val))
        
        # 4. Lemmatization/stemming with POS context
        unigrams = []
        unigram_pos_tags = []  # Track POS tags for filtered tokens
        for word, pos_tag_val in tagged_tokens:
            if self.use_pos_tagging and self._pos_tagger_ready:
                wordnet_pos = self._get_wordnet_pos(pos_tag_val)
                if wordnet_pos:
                    try:
                        normalized = self.lemmatizer.lemmatize(word, pos=wordnet_pos)
                    except:
                        normalized = self.ps.stem(word)  # Fallback to stemming
                else:
                    normalized = self.ps.stem(word)
            else:
                # Original logic: use _normalize_token
                normalized = self._normalize_token(word)
            
            # Custom stopwords and length check
            if self.use_custom_stopwords and normalized in self.custom_stopwords:
                continue
            if not normalized or len(normalized) < 2:
                continue
            
            unigrams.append(normalized)
            unigram_pos_tags.append(pos_tag_val)  # Keep POS tag aligned with unigram
        
        # 5. Bigrams
        if not self.use_bigrams or len(unigrams) < 2:
            return unigrams
        
        if self.use_pos_filtered_bigrams and self.use_pos_tagging and self._pos_tagger_ready:
            # POS-filtered bigrams: use aligned POS tags
            lemmatized_tagged = list(zip(unigrams, unigram_pos_tags))
            bigrams = self._generate_pos_filtered_bigrams(lemmatized_tagged)
        else:
            # Naive bigrams (all consecutive pairs)
            bigrams = [f"{unigrams[i]}_{unigrams[i + 1]}" for i in range(len(unigrams) - 1)]
        
        return unigrams + bigrams
    
    
    def _build_term_statistics(self, pairs):
        """
        Build corpus-wide term statistics for filtering and analysis.
        
        Args:
            pairs: List of (doc_id, text) tuples
        
        Returns:
            dict: {term: {'doc_count': int, 'total_freq': int}}
        """
        from collections import defaultdict, Counter
        
        term_stats = defaultdict(lambda: {'doc_count': 0, 'total_freq': 0})
        
        for doc_id, text in pairs:
            tokens = self._preprocess(text)
            term_counts = Counter(tokens)
            
            # Document frequency: how many docs contain this term
            for term in term_counts.keys():
                term_stats[term]['doc_count'] += 1
            
            # Total frequency: sum across all docs
            for term, freq in term_counts.items():
                term_stats[term]['total_freq'] += freq
        
        return dict(term_stats)
    
    def _filter_terms_by_frequency(self, term_stats, min_freq=1, max_freq=3000):
        """
        Filter terms by frequency thresholds to remove noise.
        
        Args:
            term_stats: Output from _build_term_statistics
            min_freq: Minimum total frequency (default 1 = keep all)
            max_freq: Maximum total frequency (default 3000 = very common terms)
        
        Returns:
            set: Filtered term set
        """
        filtered = set()
        
        for term, stats in term_stats.items():
            if min_freq <= stats['total_freq'] <= max_freq:
                filtered.add(term)
        
        return filtered
    
    def _parse_cranfield_doc(self, text):
        """
        Extract title and body from document.

        Strategy:
          1. Cranfield-style: dùng ' . ' làm separator nếu hợp lệ (< 200 ký tự, >= 3 từ).
          2. Fallback: lấy 10 token đầu làm pseudo-title để BM25F vẫn hoạt động
             đúng trên hidden corpus có format khác Cranfield.

        Args:
            text: Full document content

        Returns:
            (title, body) tuple
        """
        # Strategy 1: Cranfield-style ' . ' separator
        first_period_idx = text.find(' . ')
        if first_period_idx != -1 and first_period_idx < 200:
            title = text[:first_period_idx].strip()
            body = text[first_period_idx + 3:].strip()
            if len(title.split()) >= 3:  # Đủ dài để là title thực
                return title, body

        # Strategy 2: Lấy 10 token đầu làm pseudo-title (robust với hidden corpus)
        tokens = text.split()
        if len(tokens) > 10:
            cutoff = min(10, max(1, len(tokens) // 5))  # 20% đầu, tối đa 10 token
            title = ' '.join(tokens[:cutoff])
            body = ' '.join(tokens[cutoff:])
        else:
            title = ""
            body = text

        return title, body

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
    
    def _get_median_idf(self):
        """
        Compute median IDF for filtering threshold.
        Cached for performance.
        """
        if hasattr(self, '_cached_median_idf'):
            return self._cached_median_idf
        
        idf_values = [idf for idf, _ in self.Index.values()]
        idf_values.sort()
        n = len(idf_values)
        
        if n == 0:
            self._cached_median_idf = 0.0
        elif n % 2 == 1:
            self._cached_median_idf = idf_values[n // 2]
        else:
            self._cached_median_idf = (idf_values[n//2 - 1] + idf_values[n//2]) / 2.0
        
        return self._cached_median_idf
    
    def _standard_rm3_expansion(self, original_q_probs, top_docs):
        """
        Standard RM3 expansion without filtering.
        
        Args:
            original_q_probs: {term: weight} from original query
            top_docs: [(docid, score)] elite set
        
        Returns:
            Expanded query weights {term: weight}
        """
        score_sum = sum(max(s, 0.0) for _, s in top_docs)
        feedback_weights = defaultdict(float)
        
        # Extract candidate terms from elite set
        for docid, doc_score in top_docs:
            if score_sum > 0.0:
                doc_weight = max(doc_score, 0.0) / score_sum
            else:
                doc_weight = 1.0 / max(len(top_docs), 1)

            dl = self.doc_lengths[docid]
            for term, tf in self.doc_tokens[docid].items():
                if term in self.Index:
                    idf = self.Index[term][0]
                    feedback_weights[term] += doc_weight * (tf / dl) * idf
        
        # Select top-K terms
        best_feedback = sorted(feedback_weights.items(), key=lambda x: -x[1])[:self.rm3_top_terms]
        sum_f = sum(w for _, w in best_feedback)
        
        # Blend with original query (RM3 formula)
        expanded_q_probs = defaultdict(float)
        
        # Original query terms (alpha weight)
        for t, prob in original_q_probs.items():
            expanded_q_probs[t] += self.rm3_alpha * prob
        
        # Expansion terms (1 - alpha weight)
        if sum_f > 0:
            for t, w in best_feedback:
                expanded_q_probs[t] += (1.0 - self.rm3_alpha) * (w / sum_f)
        
        return expanded_q_probs
    
    def _filtered_rm3_expansion(self, original_q_probs, top_docs):
        """
        RM3 with term quality filtering.
        
        Applies 3 filters:
        1. IDF threshold: term must be discriminative (IDF > 0.5 × median)
        2. Concentration: term must appear in 40%+ of elite docs
        3. Co-occurrence: term must co-occur with original query terms
        
        Args:
            original_q_probs: {term: weight} from original query
            top_docs: [(docid, score)] elite set
        
        Returns:
            Expanded query weights {term: weight}
        """
        # Standard RM3 candidate extraction
        score_sum = sum(max(s, 0.0) for _, s in top_docs)
        feedback_weights = defaultdict(float)
        
        for docid, doc_score in top_docs:
            if score_sum > 0.0:
                doc_weight = max(doc_score, 0.0) / score_sum
            else:
                doc_weight = 1.0 / max(len(top_docs), 1)

            dl = self.doc_lengths[docid]
            for term, tf in self.doc_tokens[docid].items():
                if term in self.Index:
                    idf = self.Index[term][0]
                    feedback_weights[term] += doc_weight * (tf / dl) * idf
        
        # NEW: Quality filtering
        original_terms = set(original_q_probs.keys())
        filtered_weights = {}
        median_idf = self._get_median_idf()
        
        for term, weight in feedback_weights.items():
            # Skip original query terms (they'll be added anyway)
            if term in original_terms:
                continue
            
            # Filter 1: IDF threshold (discriminative power)
            # Relaxed from 0.5 to 0.3 for Cranfield's technical vocabulary
            idf = self.Index[term][0]
            if idf < 0.3 * median_idf:
                continue  # Too common, not discriminative
            
            # Filter 2: Concentration (appears in multiple elite docs)
            # Lowered to 33% (1/3 docs) for small elite sets
            df_in_elite = sum(1 for d, _ in top_docs if term in self.doc_tokens[d])
            concentration = df_in_elite / len(top_docs)
            if concentration < 0.33:  # Must appear in 33%+ of elite docs
                continue
            
            # Filter 3: Co-occurrence with query terms (soft filter via boosting)
            # Don't reject, just boost terms that co-occur
            cooccur_count = 0
            for d, _ in top_docs:
                doc_terms = set(self.doc_tokens[d].keys())
                if term in doc_terms and any(qt in doc_terms for qt in original_terms):
                    cooccur_count += 1
            
            # Boost by co-occurrence strength (but don't reject if cooccur_count == 0)
            cooccur_factor = 1.0 + 0.3 * (cooccur_count / len(top_docs))
            filtered_weights[term] = weight * cooccur_factor
        
        # Select top-K after filtering
        best_filtered = sorted(filtered_weights.items(), key=lambda x: -x[1])[:self.rm3_top_terms]
        
        # Blend with original query (RM3 standard)
        expanded_q_probs = defaultdict(float)
        
        # Original query terms (alpha weight)
        for t, prob in original_q_probs.items():
            expanded_q_probs[t] += self.rm3_alpha * prob
        
        # Expansion terms (1 - alpha weight)
        if best_filtered:
            sum_expansion = sum(w for _, w in best_filtered)
            if sum_expansion > 0:
                for t, w in best_filtered:
                    expanded_q_probs[t] += (1.0 - self.rm3_alpha) * (w / sum_expansion)
        
        return expanded_q_probs

    def _bo1_expansion(self, original_q_probs, top_docs):
        """
        Bo1-style query expansion using elite set statistics.

        This keeps a deterministic, lightweight variant suitable for this repo:
        terms are ranked by divergence from collection distribution.
        """
        if not top_docs or self.total_collection_terms <= 0:
            return dict(original_q_probs)

        bo1_scores = defaultdict(float)

        for docid, _ in top_docs:
            if docid not in self.doc_tokens:
                continue
            for term, tf in self.doc_tokens[docid].items():
                if term in original_q_probs:
                    continue

                bg_prob = self.collection_term_freq.get(term, 0) / self.total_collection_terms
                if bg_prob <= 0:
                    continue

                # Bo1 intuition: prefer terms frequent in elite docs but rare globally.
                bo1_scores[term] += tf * log((1.0 + bg_prob) / bg_prob)

        best_terms = sorted(bo1_scores.items(), key=lambda x: -x[1])[:self.bo1_top_terms]
        if not best_terms:
            return dict(original_q_probs)

        expanded_q_probs = defaultdict(float)
        for t, prob in original_q_probs.items():
            expanded_q_probs[t] += self.bo1_alpha * prob

        sum_bo1 = sum(w for _, w in best_terms)
        if sum_bo1 > 0:
            for t, w in best_terms:
                expanded_q_probs[t] += (1.0 - self.bo1_alpha) * (w / sum_bo1)

        return expanded_q_probs

    def _reset_index_state(self):
        """Reset index-related caches so re-indexing stays deterministic."""
        self.Index = {}
        self.doc_norm = {}
        self.doc_lengths = {}
        self.doc_tokens = {}
        self.collection_term_freq = defaultdict(int)
        self.total_collection_terms = 0

        self.Index_title = {}
        self.Index_body = {}
        self.doc_lengths_title = {}
        self.doc_lengths_body = {}
        self.doc_norm_title = {}
        self.doc_norm_body = {}
        self.doc_tokens_title = {}
        self.doc_tokens_body = {}

        self.doc_tfidf_vectors = {}
        self.vocab_idf = {}
        self.lsi_doc_vectors = {}
        self.doc_class_probs = {}
        self.class_term_centroids = {}
        self.sklearn_classifier = None
        self.sklearn_classes = []
        self.sklearn_term_to_idx = {}
        self.sklearn_idx_to_term = []
        self.sklearn_class_centers = {}

        if hasattr(self, '_cached_median_idf'):
            delattr(self, '_cached_median_idf')

    def index(self, docfile):
        self._reset_index_state()
        if self.use_bm25f:
            return self._index_bm25f(docfile)
        else:
            return self._index_standard(docfile)
    
    def _index_standard(self, docfile):
        """Standard single-field indexing (backward compatibility)."""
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
                for term, tf in counts.items():
                    self.collection_term_freq[term] += tf
                self.total_collection_terms += length
                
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
            
        # Build TF-IDF document vectors for hybrid/LSI pipeline
        if self.use_hybrid_search or self.use_lsi or self.use_multi_stage or self.use_sklearn_classifier:
            self._build_tfidf_vectors(num_docs)

        if self.use_lsi or self.use_multi_stage:
            self._build_lsi_vectors()
        self._build_pseudo_classes()
        self._fit_sklearn_classifier()
             
        del term_doc_tf # Dọn dẹp RAM
    
    def _index_bm25f(self, docfile):
        """BM25F dual-field indexing (title + body)."""
        # Separate term collectors for each field
        term_doc_tf_title = defaultdict(list)
        term_doc_tf_body = defaultdict(list)
        
        total_length_title = 0
        total_length_body = 0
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

                # Parse into title and body
                title_text, body_text = self._parse_cranfield_doc(parts[1])
                
                # Process title field
                title_tokens = self._preprocess(title_text)
                title_counts = Counter(title_tokens)
                title_length = len(title_tokens)
                
                self.doc_lengths_title[docid] = title_length
                self.doc_tokens_title[docid] = title_counts
                
                for term, tf in title_counts.items():
                    term_doc_tf_title[term].append((docid, tf))
                
                # Process body field
                body_tokens = self._preprocess(body_text)
                body_counts = Counter(body_tokens)
                body_length = len(body_tokens)
                
                self.doc_lengths_body[docid] = body_length
                self.doc_tokens_body[docid] = body_counts
                
                for term, tf in body_counts.items():
                    term_doc_tf_body[term].append((docid, tf))
                
                # Also populate combined structures for RM3/hybrid compatibility
                combined_tokens = title_tokens + body_tokens
                combined_counts = Counter(combined_tokens)
                self.doc_lengths[docid] = len(combined_tokens)
                self.doc_tokens[docid] = combined_counts
                for term, tf in combined_counts.items():
                    self.collection_term_freq[term] += tf
                self.total_collection_terms += len(combined_tokens)
                
                total_length_title += title_length
                total_length_body += body_length
                num_docs += 1

        if num_docs == 0: 
            return
            
        avgdl_title = total_length_title / num_docs if num_docs > 0 else 1.0
        avgdl_body = total_length_body / num_docs if num_docs > 0 else 1.0

        # Compute norms for title field
        for docid, length in self.doc_lengths_title.items():
            self.doc_norm_title[docid] = self.k1 * (1.0 - self.b + self.b * (length / avgdl_title))

        # Compute norms for body field
        for docid, length in self.doc_lengths_body.items():
            self.doc_norm_body[docid] = self.k1 * (1.0 - self.b + self.b * (length / avgdl_body))

        # Build title index with IDF
        for term, postings in term_doc_tf_title.items():
            df = len(postings)
            idf = log((num_docs - df + 0.5) / (df + 0.5) + 1.0)
            self.Index_title[term] = (idf, postings)
        
        # Build body index with IDF
        for term, postings in term_doc_tf_body.items():
            df = len(postings)
            idf = log((num_docs - df + 0.5) / (df + 0.5) + 1.0)
            self.Index_body[term] = (idf, postings)
        
        # Build combined index for RM3/hybrid compatibility
        term_doc_tf_combined = defaultdict(list)
        for docid, counts in self.doc_tokens.items():
            for term, tf in counts.items():
                term_doc_tf_combined[term].append((docid, tf))
        
        for term, postings in term_doc_tf_combined.items():
            df = len(postings)
            idf = log((num_docs - df + 0.5) / (df + 0.5) + 1.0)
            self.Index[term] = (idf, postings)
            self.vocab_idf[term] = idf
        
        # Build TF-IDF document vectors for hybrid/LSI pipeline
        if self.use_hybrid_search or self.use_lsi or self.use_multi_stage or self.use_sklearn_classifier:
            self._build_tfidf_vectors(num_docs)

        if self.use_lsi or self.use_multi_stage:
            self._build_lsi_vectors()
        self._build_pseudo_classes()
        self._fit_sklearn_classifier()
             
        # Cleanup
        del term_doc_tf_title
        del term_doc_tf_body
        del term_doc_tf_combined

    def _build_pseudo_classes(self):
        """Build deterministic pseudo classes and class centroids from indexed docs."""
        self.doc_class_probs = {}
        self.class_term_centroids = {}
        if not self.doc_tokens:
            return

        num_classes = max(2, int(self.classification_num_classes))
        class_sums = defaultdict(lambda: defaultdict(float))
        class_doc_counts = defaultdict(int)

        for docid, counts in self.doc_tokens.items():
            if not counts:
                continue
            total_terms = sum(counts.values())
            if total_terms < self.classification_min_doc_terms:
                continue

            term_weights = {}
            for term, tf in counts.items():
                idf = self.vocab_idf.get(term, 1.0)
                term_weights[term] = tf * max(0.1, idf)
            if not term_weights:
                continue

            top_terms = sorted(term_weights.items(), key=lambda x: (-x[1], x[0]))[:max(1, int(self.pseudo_label_top_terms))]
            class_votes = defaultdict(float)
            for term, weight in top_terms:
                class_id = int(hashlib.md5(term.encode("utf-8")).hexdigest(), 16) % num_classes
                class_votes[class_id] += weight
            vote_sum = sum(class_votes.values())
            if vote_sum <= 0.0:
                continue
            probs = {cid: w / vote_sum for cid, w in class_votes.items() if w > 0.0}
            if not probs:
                continue

            self.doc_class_probs[docid] = probs
            for class_id, prob in probs.items():
                class_doc_counts[class_id] += prob

            inv_total = 1.0 / total_terms
            for class_id, prob in probs.items():
                for term, tf in counts.items():
                    class_sums[class_id][term] += prob * tf * inv_total

        for class_id, term_weights in class_sums.items():
            if class_doc_counts[class_id] <= 0:
                continue
            averaged = {t: w / class_doc_counts[class_id] for t, w in term_weights.items()}
            norm = sqrt(sum(v * v for v in averaged.values()))
            if norm > 0:
                self.class_term_centroids[class_id] = {t: v / norm for t, v in averaged.items()}
            else:
                self.class_term_centroids[class_id] = {}

    def _build_extra_feature_values(self, term_weights):
        """Compute extra features shared by docs/query for classifier stability."""
        if not term_weights:
            return [0.0, 0.0, 0.0]
        terms = list(term_weights.keys())
        uniq = len(terms)
        # Coverage proxy: bounded by vocabulary diversity.
        coverage = uniq / (uniq + 8.0)
        idf_values = [self.vocab_idf.get(t, 0.0) for t in terms]
        avg_idf = (sum(idf_values) / len(idf_values)) if idf_values else 0.0
        avg_idf_norm = avg_idf / (avg_idf + 2.0) if avg_idf > 0 else 0.0
        median_idf = self._get_median_idf()
        high_ratio = 0.0
        if idf_values:
            high_ratio = sum(1 for v in idf_values if v >= median_idf) / len(idf_values)
        return [coverage, avg_idf_norm, high_ratio]

    def _build_sklearn_matrices(self):
        """Build sparse matrix and labels for sklearn training from TF-IDF vectors."""
        if not self.doc_tfidf_vectors or not self.doc_class_probs:
            return None, None, None
        try:
            from scipy.sparse import csr_matrix
        except Exception:
            return None, None, None

        # Stable vocabulary order for deterministic indexing.
        vocab_terms = sorted(self.vocab_idf.keys())
        self.sklearn_idx_to_term = vocab_terms
        self.sklearn_term_to_idx = {t: i for i, t in enumerate(vocab_terms)}

        doc_ids = sorted(d for d in self.doc_tfidf_vectors if d in self.doc_class_probs)
        if not doc_ids:
            return None, None, None

        data = []
        indices = []
        indptr = [0]
        labels = []
        class_counts = defaultdict(int)
        extra_dim = int(self.sklearn_extra_feature_count)
        for docid in doc_ids:
            vec = self.doc_tfidf_vectors.get(docid, {})

            doc_class = max(self.doc_class_probs[docid].items(), key=lambda x: (x[1], -x[0]))[0]
            row_indices = []
            row_data = []

            for term in sorted(vec.keys()):
                col = self.sklearn_term_to_idx.get(term)
                if col is None:
                    continue
                row_indices.append(col)
                row_data.append(vec[term])

            extra_features = self._build_extra_feature_values(vec)
            base_offset = len(vocab_terms)
            for i in range(min(extra_dim, len(extra_features))):
                row_indices.append(base_offset + i)
                row_data.append(extra_features[i])

            if not row_indices:
                continue
            labels.append(doc_class)
            class_counts[doc_class] += 1
            for col, value in sorted(zip(row_indices, row_data), key=lambda x: x[0]):
                indices.append(col)
                data.append(value)
            indptr.append(len(data))

        if len(class_counts) < 2:
            return None, None, None

        x_mat = csr_matrix((data, indices, indptr), shape=(len(labels), len(vocab_terms) + extra_dim))
        return x_mat, labels, class_counts

    def _fit_sklearn_classifier(self):
        """Fit LinearSVC + calibrated probabilities from internal pseudo labels."""
        self.sklearn_classifier = None
        self.sklearn_classes = []
        self.sklearn_class_centers = dict(self.class_term_centroids)
        if not self.use_sklearn_classifier:
            return

        try:
            from sklearn.svm import LinearSVC
            from sklearn.calibration import CalibratedClassifierCV
        except Exception:
            return

        x_mat, labels, class_counts = self._build_sklearn_matrices()
        if x_mat is None or not labels:
            return

        min_per_class = min(class_counts.values())
        if min_per_class < 2:
            return
        cv = min(int(self.sklearn_calibration_cv), int(min_per_class))
        cv = max(2, cv)

        try:
            base_model = LinearSVC(random_state=0, max_iter=2000)
            calibrated = CalibratedClassifierCV(base_estimator=base_model, cv=cv, method='sigmoid')
            calibrated.fit(x_mat, labels)
            self.sklearn_classifier = calibrated
            self.sklearn_classes = list(calibrated.classes_)
        except Exception:
            self.sklearn_classifier = None
            self.sklearn_classes = []

    def _build_query_sparse_vector(self, query_weights):
        """Create one-row sparse query vector in sklearn TF-IDF feature space."""
        if not self.sklearn_term_to_idx:
            return None
        try:
            from scipy.sparse import csr_matrix
        except Exception:
            return None

        data = []
        indices = []
        for term in sorted(query_weights.keys()):
            idx = self.sklearn_term_to_idx.get(term)
            if idx is None:
                continue
            data.append(query_weights[term] * self.vocab_idf.get(term, 1.0))
            indices.append(idx)

        extra_features = self._build_extra_feature_values(query_weights)
        base_offset = len(self.sklearn_idx_to_term)
        for i in range(min(int(self.sklearn_extra_feature_count), len(extra_features))):
            data.append(extra_features[i])
            indices.append(base_offset + i)

        if not data:
            return None
        indptr = [0, len(data)]
        return csr_matrix((data, indices, indptr), shape=(1, len(self.sklearn_idx_to_term) + int(self.sklearn_extra_feature_count)))

    def _infer_query_class_probs(self, query_weights):
        """Infer query class distribution from sklearn model, fallback to centroids."""
        if self.use_sklearn_classifier and self.sklearn_classifier is not None:
            try:
                x_q = self._build_query_sparse_vector(query_weights)
                if x_q is not None:
                    probs = self.sklearn_classifier.predict_proba(x_q)[0]
                    out = {}
                    for i, cls in enumerate(self.sklearn_classes):
                        p = float(probs[i])
                        if p > 0.0:
                            out[int(cls)] = p
                    if out:
                        total = sum(out.values())
                        if total > 0:
                            return {k: v / total for k, v in out.items()}
            except Exception:
                pass

        if not self.class_term_centroids or not query_weights:
            return {}
        raw_scores = {}
        for class_id, centroid in self.class_term_centroids.items():
            if not centroid:
                continue
            dot = 0.0
            for term, qw in query_weights.items():
                dot += qw * centroid.get(term, 0.0)
            if dot > 0.0:
                raw_scores[class_id] = dot
        if not raw_scores:
            return {}
        total = sum(raw_scores.values())
        if total <= 0.0:
            return {}
        return {cid: score / total for cid, score in raw_scores.items()}

    def _select_prefilter_docs(self, query_class_probs):
        """Select candidate docs by class compatibility before retrieval scoring."""
        if not self.use_classification_prefilter or not query_class_probs or not self.doc_class_probs:
            return None

        compat = []
        for docid, probs in self.doc_class_probs.items():
            score = 0.0
            for class_id, q_prob in query_class_probs.items():
                score += q_prob * probs.get(class_id, 0.0)
            if score > 0.0:
                compat.append((docid, score))

        if not compat:
            return None

        compat.sort(key=lambda x: (-x[1], x[0]))
        max_score = compat[0][1]
        if max_score < float(self.classification_prefilter_confidence):
            return None
        threshold = float(self.classification_prefilter_threshold) * max_score
        selected = [docid for docid, score in compat if score >= threshold]

        min_ratio = min(1.0, max(0.0, float(self.classification_prefilter_min_ratio)))
        min_docs = max(1, int(min_ratio * len(self.doc_class_probs)))
        if len(selected) < min_docs:
            selected = [docid for docid, _ in compat[:min_docs]]

        max_docs = max(min_docs, int(self.classification_prefilter_max_docs))
        if len(selected) > max_docs:
            selected = selected[:max_docs]
        if not selected:
            return None
        return set(selected)

    def _apply_classification_rerank(self, base_scores, query_class_probs, query_terms=None):
        """Soft class-aware rerank over top-K docs."""
        if not self.use_classification_rerank or not base_scores or not query_class_probs or not self.doc_class_probs:
            return base_scores
        reranked = dict(base_scores)
        top_k = max(1, int(self.classification_top_k))
        gamma = max(0.0, float(self.classification_gamma))
        feat_gamma = max(0.0, float(self.classification_feature_gamma))
        query_terms = list(query_terms or [])
        q_set = set(query_terms)
        q_idf_mean = 0.0
        if query_terms:
            q_idf_values = [self.vocab_idf.get(t, 0.0) for t in query_terms]
            if q_idf_values:
                q_idf_mean = sum(q_idf_values) / len(q_idf_values)
        head = sorted(base_scores.items(), key=lambda x: (-x[1], x[0]))[:top_k]
        for docid, score in head:
            doc_probs = self.doc_class_probs.get(docid, {})
            if not doc_probs:
                continue
            compat = 0.0
            for class_id, q_prob in query_class_probs.items():
                compat += q_prob * doc_probs.get(class_id, 0.0)

            feature_bonus = 0.0
            if q_set:
                doc_terms = set(self.doc_tokens.get(docid, {}).keys())
                matched = q_set & doc_terms
                coverage = len(matched) / max(1, len(q_set))
                idf_gain = 0.0
                if matched and q_idf_mean > 0.0:
                    idf_gain = (sum(self.vocab_idf.get(t, 0.0) for t in matched) / len(matched)) / q_idf_mean
                title_match = 0.0
                if self.doc_tokens_title:
                    title_terms = set(self.doc_tokens_title.get(docid, {}).keys())
                    title_match = len(q_set & title_terms) / max(1, len(q_set))
                feature_bonus = 0.5 * coverage + 0.3 * min(2.0, idf_gain) + 0.2 * title_match

            reranked[docid] = score * (1.0 + gamma * compat + feat_gamma * feature_bonus)
        return reranked

    def _term_lsi_features(self, term):
        """Deterministic signed hashing from term to latent dimensions."""
        dims = max(1, int(self.lsi_dimensions))
        digest = hashlib.md5(term.encode("utf-8")).digest()

        idx1 = int.from_bytes(digest[0:4], "big") % dims
        idx2 = int.from_bytes(digest[4:8], "big") % dims
        if idx2 == idx1:
            idx2 = int.from_bytes(digest[8:12], "big") % dims

        sign1 = 1.0 if (digest[12] & 1) else -1.0
        sign2 = 1.0 if (digest[13] & 1) else -1.0
        return ((idx1, sign1), (idx2, sign2))

    def _build_lsi_vectors(self):
        """
        Build latent vectors with deterministic signed hashing over TF-IDF vectors.

        This gives a lightweight semantic layer without adding heavyweight dependencies.
        """
        self.lsi_doc_vectors = {}
        if not self.doc_tfidf_vectors:
            return

        for docid, tfidf_vec in self.doc_tfidf_vectors.items():
            latent = defaultdict(float)
            for term, weight in tfidf_vec.items():
                for dim, sign in self._term_lsi_features(term):
                    latent[dim] += sign * weight

            norm = sqrt(sum(v * v for v in latent.values()))
            if norm > 0.0:
                self.lsi_doc_vectors[docid] = {d: v / norm for d, v in latent.items()}
            else:
                self.lsi_doc_vectors[docid] = {}

    def _lsi_query_vector(self, query_weights):
        """Project query weights into the same latent space as documents."""
        q_tfidf = {}
        for term, weight in query_weights.items():
            if term in self.vocab_idf:
                q_tfidf[term] = weight * self.vocab_idf[term]

        if not q_tfidf:
            return {}

        latent = defaultdict(float)
        for term, weight in q_tfidf.items():
            for dim, sign in self._term_lsi_features(term):
                latent[dim] += sign * weight

        norm = sqrt(sum(v * v for v in latent.values()))
        if norm <= 0.0:
            return {}
        return {d: v / norm for d, v in latent.items()}

    def _lsi_similarity(self, query_weights, candidates=None):
        """Cosine similarity in latent space."""
        if not self.lsi_doc_vectors:
            return {}

        q_latent = self._lsi_query_vector(query_weights)
        if not q_latent:
            return {}

        scores = {}
        docs_to_score = candidates if candidates else self.lsi_doc_vectors.keys()
        for docid in docs_to_score:
            d_vec = self.lsi_doc_vectors.get(docid)
            if not d_vec:
                continue
            dot = 0.0
            for dim, qv in q_latent.items():
                dot += qv * d_vec.get(dim, 0.0)
            scores[docid] = dot

        return scores

    def _normalize_scores(self, scores):
        if not scores:
            return {}
        s_min = min(scores.values())
        s_max = max(scores.values())
        if s_max > s_min:
            return {d: (s - s_min) / (s_max - s_min) for d, s in scores.items()}
        return {d: 1.0 for d in scores}

    def _apply_multi_stage_rerank(self, base_scores, query_weights):
        """Two-stage retrieval: stage-1 base ranking, stage-2 latent rerank."""
        if not self.use_multi_stage or not base_scores:
            return base_scores

        stage1 = sorted(base_scores.items(), key=lambda x: (-x[1], x[0]))[:self.stage1_top_k]
        candidate_ids = [docid for docid, _ in stage1]

        if self.use_lsi:
            lsi_scores = self._lsi_similarity(query_weights, candidates=candidate_ids)
        else:
            lsi_scores = self._cosine_similarity(query_weights, candidates=candidate_ids)

        if not lsi_scores:
            return base_scores

        base_norm = self._normalize_scores({docid: score for docid, score in stage1})
        lsi_norm = self._normalize_scores(lsi_scores)
        lam = self.stage2_lsi_lambda

        reranked = dict(base_scores)
        for docid in candidate_ids:
            reranked[docid] = (
                (1.0 - lam) * base_norm.get(docid, 0.0) +
                lam * lsi_norm.get(docid, 0.0)
            )
        return reranked
    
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

    def _get_scores(self, query_weights, allowed_docs=None):
        # Hàm tính điểm (Nhận đầu vào là dictionary {term: weight})
        # Check ensemble mode first
        if self.use_ensemble:
            scores = self._ensemble_score(query_weights)
        elif self.use_bm25f:
            scores = self._bm25f_score(query_weights, allowed_docs=allowed_docs)
        else:
            scores = self._bm25_score_standard(query_weights, allowed_docs=allowed_docs)

        if allowed_docs is not None:
            allowed = set(allowed_docs)
            return {docid: score for docid, score in scores.items() if docid in allowed}
        return scores
    
    def _bm25_score_standard(self, query_weights, allowed_docs=None):
        """Standard BM25+ scoring on combined index."""
        scores = defaultdict(float)
        allowed = set(allowed_docs) if allowed_docs is not None else None
        k1_plus_1 = self.k1 + 1.0
        sparse_idf_floor = 0.0
        if self.use_sparse_optimization:
            sparse_idf_floor = 0.5 * self._get_median_idf()
        
        for term, q_weight in query_weights.items():
            if term not in self.Index or q_weight <= 0: 
                continue
            
            idf, postings = self.Index[term]
            if self.use_sparse_optimization:
                if idf < sparse_idf_floor:
                    continue
                if len(postings) > self.sparse_max_postings:
                    continue
            term_base_weight = idf * q_weight 
            
            for docid, tf in postings:
                if allowed is not None and docid not in allowed:
                    continue
                # CÔNG THỨC BM25+ (Cộng thêm self.delta)
                tf_part = ((tf * k1_plus_1) / (tf + self.doc_norm[docid])) + self.delta
                scores[docid] += term_base_weight * tf_part
                
        return scores
    
    def _bm25f_score(self, query_weights, allowed_docs=None):
        """
        BM25F field-weighted scoring.
        Combines title and body scores with weights.
        
        Args:
            query_weights: {term: weight} dictionary
        
        Returns:
            {docid: score} dictionary
        """
        # Score on title field
        title_scores = self._get_scores_field(query_weights, field='title', allowed_docs=allowed_docs)
        
        # Score on body field
        body_scores = self._get_scores_field(query_weights, field='body', allowed_docs=allowed_docs)
        
        # Weighted combination: alpha for title, (1-alpha) for body
        alpha = self.bm25f_alpha
        combined = {}
        all_docs = set(title_scores.keys()) | set(body_scores.keys())
        
        for docid in all_docs:
            combined[docid] = (
                alpha * title_scores.get(docid, 0.0) +
                (1 - alpha) * body_scores.get(docid, 0.0)
            )
        
        return combined
    
    def _get_scores_field(self, query_weights, field='body', allowed_docs=None):
        """
        BM25+ scoring on a specific field (title or body).
        
        Args:
            query_weights: {term: weight}
            field: 'title' or 'body'
        
        Returns:
            {docid: score}
        """
        if field == 'title':
            index_dict = self.Index_title
            norm_dict = self.doc_norm_title
        else:
            index_dict = self.Index_body
            norm_dict = self.doc_norm_body
        
        scores = defaultdict(float)
        allowed = set(allowed_docs) if allowed_docs is not None else None
        k1_plus_1 = self.k1 + 1.0
        sparse_idf_floor = 0.0
        if self.use_sparse_optimization:
            sparse_idf_floor = 0.5 * self._get_median_idf()
        
        for term, q_weight in query_weights.items():
            if term not in index_dict or q_weight <= 0:
                continue
                
            idf, postings = index_dict[term]
            if self.use_sparse_optimization:
                if idf < sparse_idf_floor:
                    continue
                if len(postings) > self.sparse_max_postings:
                    continue
            term_base_weight = idf * q_weight
            
            for docid, tf in postings:
                if allowed is not None and docid not in allowed:
                    continue
                # BM25+ formula
                if docid in norm_dict:
                    tf_part = ((tf * k1_plus_1) / (tf + norm_dict[docid])) + self.delta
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
    
    def _reciprocal_rank_fusion(self, rankings, k=60):
        """
        Fuse multiple rankings using Reciprocal Rank Fusion.
        
        RRF is robust to score distribution differences across rankers.
        Formula: RRF(d) = Σ_i 1/(k + rank_i(d)) where k=60 (standard from TREC)
        
        Args:
            rankings: List of [(docid, score)] lists (each sorted desc by score)
            k: RRF constant (default 60, standard from TREC literature)
        
        Returns:
            {docid: rrf_score}
        """
        rrf_scores = defaultdict(float)
        
        for ranking in rankings:
            for rank, (docid, score) in enumerate(ranking, start=1):
                rrf_scores[docid] += 1.0 / (k + rank)
        
        return dict(rrf_scores)

    # --- ENSEMBLE SCORING METHODS ---
    
    def _tfidf_score(self, query_weights):
        """
        Pure TF-IDF scoring (similar to notebook approach).
        Uses normalized document vectors and cosine similarity.
        """
        scores = {}
        
        # Build query TF-IDF vector
        q_norm = sqrt(sum(w * w for w in query_weights.values())) or 1.0
        q_tfidf = {t: w / q_norm for t, w in query_weights.items()}
        
        # Score each document
        for docid, d_vec in self.doc_tfidf_vectors.items():
            # Cosine similarity between query and document
            similarity = sum(q_tfidf.get(t, 0) * d_vec.get(t, 0) 
                           for t in set(q_tfidf) & set(d_vec))
            if similarity > 0:
                scores[docid] = similarity
        
        return scores
    
    def _bm25plus_score(self, query_weights):
        """
        BM25+ scoring (already implemented, this is a wrapper).
        """
        return self._bm25_score_standard(query_weights)
    
    def _bm25_classic_score(self, query_weights):
        """
        Classic BM25 scoring (without delta bonus).
        """
        scores = defaultdict(float)
        k1_plus_1 = self.k1 + 1.0
        
        for term, q_weight in query_weights.items():
            if term not in self.Index or q_weight <= 0: 
                continue
            
            idf, postings = self.Index[term]
            term_base_weight = idf * q_weight 
            
            for docid, tf in postings:
                # Classic BM25 (no delta)
                tf_part = (tf * k1_plus_1) / (tf + self.doc_norm[docid])
                scores[docid] += term_base_weight * tf_part
                
        return scores
    
    def _language_model_score(self, query_weights):
        """
        Simple Language Model scoring with Dirichlet smoothing.
        P(q|d) = Π P(t|d) where P(t|d) = (tf + μ*P(t|C)) / (dl + μ)
        """
        mu = 2000  # Dirichlet smoothing parameter
        scores = {}
        
        # Collection statistics
        total_terms = self.total_collection_terms or 1
        
        for docid, doc_tokens in self.doc_tokens.items():
            doc_length = self.doc_lengths.get(docid, 1)
            log_prob = 0.0
            
            for term, q_weight in query_weights.items():
                tf = doc_tokens.get(term, 0)
                # Collection probability P(t|C)
                p_collection = self.collection_term_freq.get(term, 0.5) / total_terms
                
                # Dirichlet smoothed probability
                p_term = (tf + mu * p_collection) / (doc_length + mu)
                
                if p_term > 0:
                    log_prob += q_weight * log(p_term)
            
            if log_prob != 0:
                scores[docid] = log_prob
        
        return scores
    
    def _ensemble_score(self, query_weights):
        """
        Ensemble scoring combining multiple methods.
        Uses either RRF or weighted score fusion.
        """
        method_scores = {}
        
        # Collect scores from each enabled method
        for method in self.ensemble_methods:
            if method == 'bm25':
                method_scores['bm25'] = self._bm25_classic_score(query_weights)
            elif method == 'bm25plus':
                method_scores['bm25plus'] = self._bm25plus_score(query_weights)
            elif method == 'tfidf':
                if self.doc_tfidf_vectors:
                    method_scores['tfidf'] = self._tfidf_score(query_weights)
            elif method == 'lm':
                method_scores['lm'] = self._language_model_score(query_weights)
        
        if not method_scores:
            return {}
        
        if self.use_rrf_ensemble:
            # RRF fusion (rank-based, robust)
            rankings = []
            for method, scores in method_scores.items():
                ranking = sorted(scores.items(), key=lambda x: (-x[1], x[0]))
                rankings.append(ranking)
            
            return self._reciprocal_rank_fusion(rankings, k=self.rrf_k)
        else:
            # Weighted score fusion
            # First normalize each method's scores to [0, 1]
            normalized = {}
            for method, scores in method_scores.items():
                if scores:
                    min_s = min(scores.values())
                    max_s = max(scores.values())
                    if max_s > min_s:
                        normalized[method] = {d: (s - min_s) / (max_s - min_s) 
                                             for d, s in scores.items()}
                    else:
                        normalized[method] = {d: 1.0 for d in scores}
            
            # Weighted combination
            combined = defaultdict(float)
            all_docs = set()
            for scores in normalized.values():
                all_docs.update(scores.keys())
            
            for docid in all_docs:
                for method, scores in normalized.items():
                    weight = self.ensemble_weights.get(method, 1.0 / len(normalized))
                    combined[docid] += weight * scores.get(docid, 0.0)
            
            return dict(combined)

    def _wordnet_expand_query(self, q_tokens, max_synonyms_per_term=1):
        """
        Expand query tokens với synonyms từ WordNet (Task 5).
        Chỉ thêm synonym nếu synonym đó xuất hiện trong index (tránh noise).
        """
        try:
            from nltk.corpus import wordnet
        except (ImportError, LookupError):
            return q_tokens
        
        expanded = list(q_tokens)
        seen = set(q_tokens)
        
        for token in q_tokens:
            if '_' in token:
                continue
            
            synonyms = []
            for syn in wordnet.synsets(token):
                for lemma in syn.lemmas():
                    name = lemma.name().replace('_', ' ').lower()
                    name_processed = self._normalize_token(name.replace(' ', '_'))
                    if name_processed and name_processed not in seen:
                        # Chỉ add nếu có trong index
                        if name_processed in self.Index or name_processed in self.Index_title:
                            synonyms.append(name_processed)
                            seen.add(name_processed)
            
            expanded.extend(synonyms[:max_synonyms_per_term])
        
        return expanded

    def processquery(self, query_text):
        q_tokens = self._preprocess(query_text)
        if not q_tokens: 
            return []

        if getattr(self, 'use_wordnet_expansion', False):
            q_tokens = self._wordnet_expand_query(q_tokens, max_synonyms_per_term=1)

        # Chuyển đổi truy vấn thành phân phối xác suất
        original_q_probs = self._build_query_weights(q_tokens)
        if not original_q_probs:
            return []

        # APPROACH 2: Context-aware expansion
        # Only expand if query is short (<=3 terms)
        should_expand = self.use_rm3 or self.use_bo1
        if self.use_context_aware_expansion:
            lexical_terms = [t for t in q_tokens if "_" not in t]
            if len(lexical_terms) > self.expansion_threshold_len:
                # Query is long enough, skip RM3 expansion
                should_expand = False

        query_class_probs = self._infer_query_class_probs(original_q_probs)
        allowed_docs = self._select_prefilter_docs(query_class_probs)

        # PASS 1: Truy vấn ban đầu bằng BM25+
        scores = self._get_scores(original_q_probs, allowed_docs=allowed_docs)
        
        # Branch: RM3 enabled or not
        if not should_expand or not scores:
            # No RM3: Check if hybrid search is enabled
            if self.use_hybrid_search and scores:
                # Compute cosine on top candidates
                candidate_k = self.sparse_candidate_k if self.use_sparse_optimization else 1000
                top_candidates = sorted(scores.items(), key=lambda x: -x[1])[:candidate_k]
                candidate_ids = [docid for docid, _ in top_candidates]
                
                q_vector = self._build_query_weights(q_tokens)
                cosine_scores = self._cosine_similarity(q_vector, candidates=candidate_ids)
                
                # Hybrid fusion: RRF (rank-based) or score-based
                if self.use_rrf:
                    # Rank-based fusion (robust to score distribution differences)
                    bm25_ranking = sorted(scores.items(), key=lambda x: (-x[1], x[0]))
                    cosine_ranking = sorted(cosine_scores.items(), key=lambda x: (-x[1], x[0]))
                    
                    rrf_scores = self._reciprocal_rank_fusion(
                        [bm25_ranking, cosine_ranking], 
                        k=self.rrf_k
                    )
                    scores = rrf_scores
                else:
                    # Score-based fusion (original)
                    scores = self._hybrid_fusion(scores, cosine_scores)

            if self.use_multi_stage:
                scores = self._apply_multi_stage_rerank(scores, original_q_probs)
            scores = self._apply_classification_rerank(scores, query_class_probs, q_tokens)
             
            return sorted(scores.items(), key=lambda x: (-x[1], x[0]))

        # PASS 2: Query expansion (RM3 hoặc Bo1)
        if self.use_bo1:
            top_docs = sorted(scores.items(), key=lambda x: -x[1])[:self.bo1_top_docs]
            expanded_q_probs = self._bo1_expansion(original_q_probs, top_docs)
        else:
            top_docs = sorted(scores.items(), key=lambda x: -x[1])[:self.rm3_top_docs]
            if self.use_term_filtering:
                expanded_q_probs = self._filtered_rm3_expansion(original_q_probs, top_docs)
            else:
                expanded_q_probs = self._standard_rm3_expansion(original_q_probs, top_docs)

        # PASS 3: Truy vấn lần cuối với câu truy vấn đã được "tiến hóa"
        final_scores = self._get_scores(expanded_q_probs, allowed_docs=allowed_docs)

        # Blend điểm gốc + điểm mở rộng để tăng MAP nhưng vẫn giữ ổn định truy vấn ban đầu.
        lam = self.rm3_blend_lambda
        combined_scores = {}
        for docid in set(scores.keys()) | set(final_scores.keys()):
            combined_scores[docid] = (1.0 - lam) * scores.get(docid, 0.0) + lam * final_scores.get(docid, 0.0)
        
        # APPROACH 2: Hybrid Search (BM25 + Cosine)
        if self.use_hybrid_search:
            # Use combined_scores as BM25 input
            # Compute cosine only on candidates (top-1000 from BM25)
            candidate_k = self.sparse_candidate_k if self.use_sparse_optimization else 1000
            top_candidates = sorted(combined_scores.items(), key=lambda x: -x[1])[:candidate_k]
            candidate_ids = [docid for docid, _ in top_candidates]
            
            # Compute cosine scores
            q_vector = self._build_query_weights(q_tokens)  # Use original query
            cosine_scores = self._cosine_similarity(q_vector, candidates=candidate_ids)
            
            # Hybrid fusion: RRF (rank-based) or score-based
            if self.use_rrf:
                # Rank-based fusion (robust to score distribution differences)
                bm25_ranking = sorted(combined_scores.items(), key=lambda x: (-x[1], x[0]))
                cosine_ranking = sorted(cosine_scores.items(), key=lambda x: (-x[1], x[0]))
                
                rrf_scores = self._reciprocal_rank_fusion(
                    [bm25_ranking, cosine_ranking], 
                    k=self.rrf_k
                )
                combined_scores = rrf_scores
            else:
                # Score-based fusion (original)
                combined_scores = self._hybrid_fusion(combined_scores, cosine_scores)

        if self.use_multi_stage:
            combined_scores = self._apply_multi_stage_rerank(combined_scores, original_q_probs)
        combined_scores = self._apply_classification_rerank(combined_scores, query_class_probs, q_tokens)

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
