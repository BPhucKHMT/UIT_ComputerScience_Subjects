# Hermes Decisions

## D001 — Root harness precedes runtime

- Date: 2026-08-10
- Status: accepted
- Context: Root needs operating contract and state before runtime work.
- Decision: This task creates no runtime, source, or integration.
- Consequences: Runtime behavior remains out of scope.
- Revisit when: runtime plan receives approval.

## D002 — Modular Pipeline and Artifact Segregation

- Date: 2026-09-07
- Status: accepted
- Context: Root directory was overloaded with large generated parquet/json artifacts (>1.2GB), raw CSV dumps, and flat stage scripts alongside project harness files. Harness rule layer 3 forbids `src/`.
- Decision: Segregate generated artifacts into `artifacts/` (gitignored), baselines into `experiments/`, dashboards into `apps/`, configurations into `configs/params.json`, and core pipeline into `pipeline/` package with clean public exports in `pipeline/__init__.py`. Root retains orchestrator `main.py` and required harness contracts without creating `src/`.
- Consequences: Zero file loss, clear separation of concerns, high maintainability, full compliance with harness layers 1–3.
- Revisit when: System transitions to distributed cloud jobs or installable package distributions.

## D003 — Strict New Product Discovery with Baby Age Lifecycle Modeling

- Date: 2026-09-07
- Status: accepted
- Context: Evaluation on Jan-Feb 2025 ground truth strictly excludes all items previously purchased in 2024. The legacy pipeline suffered from 7.94% wasted recommendation slots (512,171 slots) recommending previously purchased items and feature collapse (single feature `item_pop_log`), yielding 1.4869% Precision@10 and 85,489 hits on 644,970 customers.
- Decision:
  1. Enforce strict 100% 2024 history exclusion at candidate retrieval (`q_all_hist`) and evaluation (`filter_history=True`).
  2. Infer baby age by combining `account_age_days` from `user_data.parquet` (top feature with importance 185) and latest transaction progression.
  3. Introduce multi-source personalized discovery: Category Affinity, Brand Affinity, Inferred Baby Age (`inferred_baby_age`, `age_diff_months`, `age_match`), and Top-10 Brand Diversity Deduplication.
- Consequences: Wasted slots on repeat items reduced to exactly 0 (reclaiming 512,171 slots). Hits on new items increased by +18,619 (+21.8%) from 85,489 to 104,108 across all 644,970 ground truth customers. Precision@10 increased from 1.49% to 1.81%, Recall@10 from 4.16% to 6.06%. Full-dataset evaluation executes in 72 seconds under 2GB RAM.
- Revisit when: Multi-child profile clustering or real-time streaming transaction updates are implemented.
