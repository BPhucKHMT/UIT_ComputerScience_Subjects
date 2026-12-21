# Versioned Pipeline Execution Plan (v2)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Execute the complete end-to-end recommendation pipeline with all recent improvements (unblocked catalog filtering, zero 2024 repeat leakage, Scikit-Learn content similarity, native Polars matrix extraction, baby age lifecycle modeling, 10-feature LightGBM ranker, Top-10 brand diversity deduplication) using distinct versioned identifiers (`_v2`) to strictly prevent overwriting any historical files.

**Architecture:** A dedicated versioned pipeline script `run_pipeline_v2.py` coordinates Stages 1 to 4 with explicit `_v2` artifact destinations, streaming Polars queries, downcasted numeric data types, and batch chunking to guarantee memory safety under 24GB RAM.

**Tech Stack:** Python 3.12, Polars (streaming/lazy), LightGBM (lambdarank), Scikit-Learn, SciPy (COO/CSR sparse), Gensim (Word2Vec).

## Global Constraints

- NEVER overwrite existing historical artifacts (`candidates_stage1.parquet`, `lgbm_model.pkl`, `final_submission.parquet`, `result.json`).
- All v2 artifacts MUST reside in `artifacts/` under distinct names (`candidates_stage1_v2.parquet`, `lgbm_model_v2.pkl`, `temp_features_inference_v2/`, `final_submission_v2.parquet`, `result_v2.json`, `evaluation_v2.json`).
- Prevent Data Leakage:
  - Candidate history exclusion strictly covers `2024-01-01` to `2024-12-31`.
  - Validation training positive pairs strictly exclude prior purchases before the validation cutoff.
  - Evaluation ground truth strictly subtracts all 2024 purchases.
- Strict Memory Safety: Keep peak RAM under 4GB on a 24GB RAM host using Polars streaming (`scan_parquet`), downcasting (`Float32`, `Int16`, `Int8`), and batch chunking (100k users/batch).
- Never create a `src/` directory (violates harness Layer 3).

---

### Task 1: Create Versioned Pipeline Runner (`run_pipeline_v2.py`)

**Files:**
- Create: `run_pipeline_v2.py`
- Modify: `pipeline/__init__.py`

**Interfaces:**
- Consumes: `pipeline.config.load_config`, `pipeline.candidate_version4.get_candidates`, `pipeline.features.generate_features`, `pipeline.reranking.train_model`, `pipeline.eval.evaluate`.
- Produces: Command-line entrypoint `python run_pipeline_v2.py` supporting `--target-users` and writing strictly versioned `_v2` artifacts.

- [ ] **Step 1: Write `run_pipeline_v2.py` with explicit v2 paths and zero-overwrite logic**
- [ ] **Step 2: Test script compilation with `python -m py_compile run_pipeline_v2.py`**

---

### Task 2: Execute Stage 1 Candidate Generation (`candidates_stage1_v2.parquet`)

**Files:**
- Create: `artifacts/predictions/candidates_stage1_v2.parquet`

**Interfaces:**
- Consumes: `data/table/purchase_data.parquet`, `data/table/item_data.parquet`, `configs/params.json`.
- Produces: Parquet candidate table `artifacts/predictions/candidates_stage1_v2.parquet` with columns `customer_id`, `item_id`, `candidate_score`, `candidate_rank`.

- [ ] **Step 1: Execute candidate retrieval targeting the Ground Truth customer population**
- [ ] **Step 2: Assert zero leakage: verify zero items in candidates were purchased in 2024**
- [ ] **Step 3: Assert file existence and schema integrity of `candidates_stage1_v2.parquet`**

---

### Task 3: Execute Stage 2 Feature Engineering & LightGBM Training (`lgbm_model_v2.pkl`)

**Files:**
- Create: `artifacts/models/lgbm_model_v2.pkl`
- Create: `artifacts/cache/temp_features_train_v2/`

**Interfaces:**
- Consumes: `candidates_stage1_v2.parquet`, `data/table/purchase_data.parquet`, `data/table/user_data.parquet`, `data/table/item_data.parquet`.
- Produces: Pickled LightGBM Ranker model `artifacts/models/lgbm_model_v2.pkl` trained with 10 features.

- [ ] **Step 1: Extract novel positives in validation window and hard negatives from v2 candidates**
- [ ] **Step 2: Compute 10 features (including inferred baby age, brand loyalty, category loyalty)**
- [ ] **Step 3: Fit `LGBMRanker(objective='lambdarank')` and persist to `artifacts/models/lgbm_model_v2.pkl`**

---

### Task 4: Execute Stage 3 Batch Inference & Top-10 Brand Deduplication (`final_submission_v2.parquet`)

**Files:**
- Create: `artifacts/predictions/final_submission_v2.parquet`
- Create: `artifacts/results/result_v2.json`
- Create: `artifacts/cache/temp_features_inference_v2/`

**Interfaces:**
- Consumes: `candidates_stage1_v2.parquet`, `lgbm_model_v2.pkl`.
- Produces: Ranked predictions `final_submission_v2.parquet` with max 2 items per brand per user.

- [ ] **Step 1: Generate scored inference feature chunks under `artifacts/cache/temp_features_inference_v2/`**
- [ ] **Step 2: Apply Top-10 selection with Brand Diversity Deduplication**
- [ ] **Step 3: Write `final_submission_v2.parquet` and export `result_v2.json`**

---

### Task 5: Execute Stage 4 Evaluation against `final_groundtruth.pkl`

**Files:**
- Create: `artifacts/metrics/evaluation_v2.json`

**Interfaces:**
- Consumes: `final_submission_v2.parquet`, `data/final_groundtruth.pkl`, `data/table/purchase_data.parquet`.
- Produces: Structured evaluation receipt in `evaluation_v2.json` with Precision@10, Recall@10, NDCG@10.

- [ ] **Step 1: Run `pipeline.eval.evaluate(..., filter_history=True)` on 100% of Ground Truth customers**
- [ ] **Step 2: Assert zero repeat leakage (0 wasted slots)**
- [ ] **Step 3: Save evaluation receipt to `artifacts/metrics/evaluation_v2.json`**

---

### Task 6: Documentation & Final Audit

**Files:**
- Modify: `PROGRESS.md`
- Modify: `DECISIONS.md`
- Modify: `feature-list.json`

- [ ] **Step 1: Run harness layers 1, 2, 3 verification**
- [ ] **Step 2: Update progress records and decision log**
- [ ] **Step 3: Report final verified results to user**
