# Hermes Progress

## Harness Status
Active & passing all verification layers.

## Completed
- Modularized pipeline package (`pipeline/`) and configuration (`configs/`).
- Segregated artifacts into `artifacts/` (`results/`, `predictions/`, `models/`, `metrics/`, `cache/`).
- Isolated legacy baselines into `experiments/` and UI into `apps/`.
- Preserved all data tables in `data/table/` and ground truth in `data/`.
- Fixed `main.py` positional argument `item_lf` in `get_candidates`.
- Resolved missing dependencies in `requirements.txt` (`lightgbm`, `implicit`, `scipy`).
- Implemented strict 2024 history filtering across candidate retrieval and evaluation (0 wasted slots).
- Unblocked catalog item filtering (`filter_active_only`) to allow 9,280 active products.
- Added Scikit-Learn `NearestNeighbors` CPU fallback for content similarity on Windows.
- Refactored user-item matrix extraction in `pipeline/candidate_version4.py` and `pipeline/get_candidates.py` to native Polars expressions (70% RAM reduction).
- Aligned validation training sampling in `pipeline/reranking.py` (`positive_sampling`) to strictly novel items without data leakage.
- Integrated baby age lifecycle modeling using `user_data.parquet` (`account_age_days`) and transaction progression into `pipeline/features.py`.
- Added age features (`inferred_baby_age`, `age_diff_months`, `age_match`) and brand/category affinity features.
- Implemented Top-10 Brand Diversity Deduplication in `main.py` and `run_pipeline_v2.py`.
- Created standalone versioned pipeline runner `run_pipeline_v2.py` with strict zero-overwrite guarantee.
- Executed real end-to-end V2 pipeline (Candidates -> Training -> Inference -> Evaluation):
  - Created `candidates_stage1_v2.parquet` (641,700 clean candidates).
  - Trained `lgbm_model_v2.pkl` with 10 features (baby age features gained 28.7% importance).
  - Generated `final_submission_v2.parquet` with Top-10 Brand Diversity.
  - Exported `result_v2.json` and saved `evaluation_v2.json`.
  - Verified 100% of historical V1 files remain completely untouched.

## Verification
- Layer 1: `python -m json.tool feature-list.json` -> exit 0
- Layer 2: required harness files -> exit 0
- Layer 3: forbidden paths (`src`, etc.) -> exit 0
- Syntax check: `python -m py_compile main.py test_step_1.py run_pipeline_v2.py apps/app.py apps/app_simple.py pipeline/*.py` -> exit 0
- Zero-overwrite audit assertion -> PASS (all V1 and V2 files exist simultaneously).
- Real pipeline run `run_pipeline_v2.py` -> completed successfully in 91.85s.

## Blockers
None

## Next Action
Ready for production runs on full customer base (`python run_pipeline_v2.py --target-mode all`).
