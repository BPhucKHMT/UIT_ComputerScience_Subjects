# Repository Guidelines

## Project Overview

Python recommendation system for ConCung e-commerce: retrieve candidate products from purchase history, rerank them with LightGBM, and inspect results in Streamlit. Evaluation emphasizes **new-product discovery**, excluding historical purchases from ground truth. Customer datasets are private; do not assume a fresh checkout contains the local data or model artifacts.

## Architecture & Data Flow

The project uses the root controller `main.py` with a reusable `pipeline/` package, a `configs/` directory, and organized `apps/`, `experiments/`, and `artifacts/` directories; it is not an installed service.

1. `main.py` loads `configs/params.json` through `pipeline.config.load_config()` and lazy-scans item, user, and purchase Parquet tables in `data/table/`. It derives `created_date` from transaction date components.
2. **Retrieval:** `main.py` imports `pipeline.candidate_version4` as `gc_module`, not `pipeline.get_candidates`. Retrieval combines ALS, BPR, Item2Vec, content similarity through FAISS, trending items, and MMR diversification; candidate filtering handles purchase history and item eligibility. Results are cached in `artifacts/predictions/candidates_stage1.parquet`.
3. **Training:** `pipeline.reranking` samples validation-window positives and candidate-based hard negatives. `pipeline.features.generate_features()` writes batched Parquet features under `artifacts/cache/`; `train_model()` trains a customer-grouped LightGBM LambdaRanker saved to `artifacts/models/lgbm_model.pkl`. The current active feature list in `main.py` contains only `item_pop_log`; richer feature code is largely disabled or zero-filled.
4. **Inference:** cached feature chunks under `artifacts/cache/` are scored, reduced to top ten per customer, and supplemented by `pipeline.candidate_version4.get_advanced_fallback()` using gender/region segment popularity and global trending. Outputs are `artifacts/predictions/final_submission.parquet` and `artifacts/results/result.json` (customer IDs mapped to item lists).
5. **Evaluation/UI:** `pipeline.eval.evaluate()` computes discovery metrics when ground truth is available. Streamlit apps in `apps/` read saved artifacts rather than running training.

**Execution traps:** the cached-candidate branch limits candidates to 1,000 users. Existing final results are detected but not actually resumed. Treat these as current limitations, not intended full-dataset behavior.

## Key Directories

- Root: `main.py` executable controller, harness documentation, and package configuration; there is no `src/` package.
- `pipeline/`: reusable retrieval, feature generation, reranking, evaluation, and public package exports.
- `configs/`: runtime JSON configuration (`params.json`).
- `artifacts/`: generated predictions, results, models, metrics, and runtime caches. Keep generated files out of source changes.
- `apps/`: Streamlit dashboards (`app.py` and `app_simple.py`).
- `experiments/`: alternative candidate/reranking scripts and exploratory test code.
- `data/table/`: prepared transaction, customer, and catalog tables. Main inputs are `purchase_data.parquet`, `user_data.parquet`, and `item_data.parquet`.
- `data/`: ground-truth pickles and source data; `final_groundtruth.pkl` is used by pipeline evaluation.
- `notebook/`: preprocessing, EDA, temporal checks, availability audits, and interactive evaluation. Start with `recommendation-preprocess.ipynb` for preparation context.
- `artifacts/cache/temp_features_inference/`: reusable feature/prediction chunks. Training and retrieval also create temporary directories at runtime.

## Import Pattern

The root controller imports reusable functionality through the package namespace:

```python
from pipeline.config import load_config
import pipeline.candidate_version4 as gc_module
import pipeline.features as feat
import pipeline.reranking as rank
import pipeline.eval as eval_module
```

## Development Commands

Run from the **repository root**: configuration and dataset paths resolve against the working directory.

```bash
python -m pip install -r requirements.txt
python main.py                              # expensive, artifact-writing pipeline; see execution traps
python test_step_1.py                        # data-dependent candidate recall evaluation
streamlit run apps/app.py                    # detailed audit dashboard
streamlit run apps/app_simple.py             # lightweight prediction/ground-truth comparison
```

Installation is not a complete environment guarantee: check platform-specific FAISS and CUDA requirements below. Pipeline/evaluation commands require prepared data and can overwrite outputs. There is no configured build, lint, formatter, type-check, or automated test-suite command.

## Code Conventions & Common Patterns

- Follow existing Python style: four-space indentation, `snake_case` functions/variables, uppercase constants, and dataclass configuration (`AppConfig`). Existing comments mix English and Vietnamese; no formatter configuration establishes a stricter style.
- Prefer Polars lazy scans, expression-based transforms, joins, and batched Parquet writes for large tables. Pandas/NumPy conversions occur at model and pickle boundaries; avoid eagerly materializing full datasets unnecessarily.
- Preserve `customer_id`, `item_id`, `target`, and `pred_score` contracts. Explicitly align ID/target dtypes before joins or concatenation. Ranker groups must match contiguous customer-sorted training rows; training and inference must use the same ordered feature list.
- Time windows come from `AppConfig.create_query_string()`. Preserve history/validation separation when changing sampling or features; some retrieval trending logic uses both windows, so inspect cutoff semantics rather than assuming every helper is leakage-safe.
- Dependencies are passed as DataFrames/LazyFrames, query dictionaries, configuration, and optional models. There is no dependency-injection framework. Execution is synchronous; native numerical libraries supply threading/GPU acceleration rather than `asyncio`.
- Disk artifacts are pipeline state. `_SUCCESS` markers permit feature-cache reuse without proving that inputs, configuration, or model are unchanged. Deliberately invalidate affected caches after contract changes; do not reuse stale predictions as verification.
- Scripts use print-based diagnostics and broad exception handlers; `main.py` catches errors and prints a traceback. Inspect logs and artifacts, not just process exit status. GPU probes use CPU fallbacks, but that does not make all imported packages optional.
- Streamlit uses cached loaders and session state for user selection. `apps/app.py` stores the selected customer under `current_user_id`.
- Treat pickles as trusted-local inputs only. Keep customer data, large generated predictions, and temporary caches out of source changes; inspect `.gitignore` before staging artifacts.

## Important Files

- `main.py`: root entrypoint and orchestration of retrieval, training, inference, fallback, and evaluation.
- `pipeline/__init__.py`: public package exports for the core pipeline interfaces.
- `pipeline/config.py`, `configs/params.json`: `AppConfig`, rolling time-window queries, and authoring parameters. Some stage settings are hardcoded in `main.py` instead.
- `pipeline/candidate_version4.py`: active retrieval and segment fallback. `pipeline/get_candidates.py` currently duplicates it but is not the pipeline import; editing only that file will not change `main.py` behavior.
- `pipeline/features.py`, `pipeline/reranking.py`, `pipeline/eval.py`: feature caching, LambdaRank training/sampling, and discovery evaluation.
- `experiments/candidate_version3.py`, `experiments/reranking_lasso.py`, `experiments/reranking_logistic.py`: alternative baselines, not the default pipeline.
- `apps/app.py`: reads `artifacts/predictions/final_submission.parquet` and `data/groundtruth.pkl`; its model-weight panel supports LightGBM importances and linear-model coefficients.
- `apps/app_simple.py`: reads `artifacts/results/final_submission.json`, falling back to `artifacts/results/result.json`, and `data/final_groundtruth.pkl`.
- `requirements.txt`, `.vscode/settings.json`, `.gitignore`: dependency declarations, Conda editor preference, and artifact exclusions.

## Runtime/Tooling Preferences

- Use Python and pip, not Node/Bun. README advertises Python 3.8+, but no enforced interpreter version or lockfile establishes a reproducible environment. VS Code settings prefer Conda.
- Requirements use lower bounds rather than exact pins. Active code additionally imports `lightgbm`, `implicit`, and `scipy`; these are absent from `requirements.txt`.
- `faiss-cpu` is declared only for Linux/macOS even though active retrieval imports FAISS on Windows too. Provision a compatible FAISS installation for the target environment.
- Requirements select `cupy-cuda11x` on Linux/Windows; CUDA acceleration requires compatible NVIDIA hardware and libraries. CPU fallback paths exist, but a successful CuPy install does not establish usable GPU support.
Retrieval sets native thread limits (`N_THREADS = 10`); LightGBM uses `n_jobs=4` to avoid thread/memory spikes. With 45M transaction rows and 24GB RAM, always use Polars streaming (`scan_parquet`), batch inference in 100k chunks, and downcast numeric types to `Float32`/`Int16`.

## Testing & QA

- **Strict Evaluation Scope Rule**: Internal iterations and smoke tests may use small bounded samples, but all final deliverables, performance reports, and evaluation benchmarks reported to the user MUST be evaluated on MAX USERS (100% of all 644,970 Ground Truth customers in `data/final_groundtruth.pkl`). Absolutely never report partial sample metrics as final results to the user.
- No configured pytest/unittest suite, CI pipeline, coverage tool, or coverage threshold was found. Files named `test*` are data-dependent evaluation scripts, not automated regression suites.
- `python test_step_1.py` generates/reuses `artifacts/predictions/candidates_stage_21recall.parquet`, evaluates candidate recall against `data/final_groundtruth.pkl`, and writes `artifacts/metrics/recall_metrics.json`. It requires prepared tables (or its explicitly named CSV fallback files).
`pipeline.eval.evaluate(df_final, k=10, ..., filter_history=False)` expects `customer_id`, `item_id`, and `pred_score`. It supports both `filter_history=False` (default, standard e-commerce recommendation including repeat purchases) and `filter_history=True` (novelty discovery mode). It reports Precision@K, Recall@K, and NDCG@K.
- `test.py` is incomplete: its top-level call uses undefined `pos_df`. Do not advertise it as a passing smoke test or import it for discovery.
- For pipeline changes, use a bounded, schema-correct fixture and isolated artifact paths; check ID types, candidate uniqueness, ranking order, eligibility, and cache reuse/invalidation. Compare metrics under the same data windows and history-filtering policy, not against unrelated cached runs.
- Use `notebook/check_groundtruth_availability.ipynb` for catalog eligibility checks and `notebook/check_date_item.ipynb` for temporal integrity. Recommendation metrics alone do not prove implementation correctness.
