# SVAMP Evaluation Tracker

Updated: 2026-05-19 23:50 +07

This file tracks SVAMP evaluation for `Qwen2.5-3B-Instruct` using `modal_app_clean.py`.

## Key Mapping

| Table method | Modal variant | Model source |
|---|---|---|
| Prompting | `base` | `Qwen/Qwen2.5-3B-Instruct` |
| Distill | `distill` | `/cache/merged_models/qwen25_3b_distill` |
| FTP | `ftp` | `/cache/merged_models/qwen25_3b_ftp` |
| SAG | `distill_sag` | `/cache/merged_models/qwen25_3b_distill`, `n=8` |
| FTP + SAG | `ftp_sag` | `/cache/merged_models/qwen25_3b_ftp`, `n=8` |

Notes:

- `modal_app_clean.py` runs `base`, `distill`, and `ftp` with `temperature=0.0`, `top_p=1.0`, `n=1`.
- `modal_app_clean.py` runs `distill_sag` and `ftp_sag` with `temperature=0.4`, `top_p=0.8`, `n=8`.
- SAG configs are much more expensive because `n=8`.

## Result Table

Legend:

- `-`: not run / no result folder known yet
- `no-score`: result folder exists, but `score_summary.json` is missing

| Model | Dataset | Prompting | Distill | FTP | SAG | FTP + SAG |
|---|---|---:|---:|---:|---:|---:|
| Qwen2.5-3B-Instruct | SVAMP | 22.7 | 87.3 | 86.7 | 83.7 | 88.7 |

Current scores:

```text
base:
  svamp: 22.7 (68/300), errors=0, corrected=0

distill:
  svamp: 87.3 (262/300), errors=0, corrected=0

ftp:
  svamp: 86.7 (260/300), errors=0, corrected=0

distill_sag:
  svamp: 83.7 (251/300), errors=0, corrected=0

ftp_sag:
  svamp: 88.7 (266/300), errors=0, corrected=0
```

Expected result names:

```text
qwen25_3b_base_svamp_full
qwen25_3b_distill_svamp_full
qwen25_3b_ftp_svamp_full
qwen25_3b_distill_sag_svamp_full
qwen25_3b_ftp_sag_svamp_full
```

## Setup Commands

Activate your environment and make sure the Modal profile is the new account:

```bash
cd /mnt/c/uit_HK6/cs222/final_project/agent-distillation
source /home/nguyenlambaophuc-23521208/miniconda3/envs/nlp/bin/activate
modal profile current
modal token info
```

Prepare SVAMP on the active Modal account:

```bash
modal run modal_app_clean.py::prepare_svamp_test_dataset
```

Optional 10-sample smoke test dataset:

```bash
modal run modal_app_clean.py::prepare_svamp_test_dataset --limit 10
```

Merge Qwen 3B checkpoints:

```bash
modal run modal_app_clean.py::merge_student --student-key qwen25_3b --variant distill
modal run modal_app_clean.py::merge_student --student-key qwen25_3b --variant ftp
```

Check merged models:

```bash
modal run modal_app_clean.py::list_merged_models
```

Expected merged models:

```text
/cache/merged_models/qwen25_3b_distill
/cache/merged_models/qwen25_3b_ftp
```

## Full SVAMP Commands

Prompting:

```bash
modal run --detach modal_app_clean.py::run_eval \
  --student-key qwen25_3b \
  --dataset-key svamp \
  --variant base \
  --limit 0 \
  --max-model-len 16384 \
  --max-tokens 1024 \
  --max-steps 5
```

Distill:

```bash
modal run --detach modal_app_clean.py::run_eval \
  --student-key qwen25_3b \
  --dataset-key svamp \
  --variant distill \
  --limit 0 \
  --max-model-len 16384 \
  --max-tokens 1024 \
  --max-steps 5
```

FTP:

```bash
modal run --detach modal_app_clean.py::run_eval \
  --student-key qwen25_3b \
  --dataset-key svamp \
  --variant ftp \
  --limit 0 \
  --max-model-len 16384 \
  --max-tokens 1024 \
  --max-steps 5
```

SAG:

```bash
modal run --detach modal_app_clean.py::run_eval \
  --student-key qwen25_3b \
  --dataset-key svamp \
  --variant distill_sag \
  --limit 0 \
  --max-model-len 16384 \
  --max-tokens 1024 \
  --max-steps 5
```

FTP + SAG:

```bash
modal run --detach modal_app_clean.py::run_eval \
  --student-key qwen25_3b \
  --dataset-key svamp \
  --variant ftp_sag \
  --limit 0 \
  --max-model-len 16384 \
  --max-tokens 1024 \
  --max-steps 5
```

## Smoke Test Commands

Use `svamp_10` before full runs if you want a cheaper sanity check:

```bash
for variant in base distill ftp distill_sag ftp_sag; do
  modal run --detach modal_app_clean.py::run_eval \
    --student-key qwen25_3b \
    --dataset-key svamp_10 \
    --variant $variant \
    --limit 0 \
    --max-model-len 16384 \
    --max-tokens 1024 \
    --max-steps 5
done
```

## Status Commands

List result folders:

```bash
modal run modal_app_clean.py::list_results
```

Show score:

```bash
modal run modal_app_clean.py::show_score --result-name qwen25_3b_distill_svamp_full
```

Show log:

```bash
modal run modal_app_clean.py::show_result_log --result-name qwen25_3b_distill_svamp_full --tail-lines 200
```

Stream detached app logs:

```bash
modal app logs <APP_ID>
```

Stop a detached app:

```bash
modal app stop <APP_ID>
```

Check running apps:

```bash
modal app list
```

## Checklist

- [ ] Confirm active Modal profile is the new account.
- [ ] Prepare full SVAMP dataset with `prepare_svamp_test_dataset`.
- [ ] Merge `qwen25_3b` distill.
- [ ] Merge `qwen25_3b` ftp.
- [x] Run Prompting / `base` on SVAMP: 22.7 (68/300).
- [x] Run Distill / `distill` on SVAMP: 87.3 (262/300).
- [x] Run FTP / `ftp` on SVAMP: 86.7 (260/300).
- [x] Run SAG / `distill_sag` on SVAMP: 83.7 (251/300).
- [x] Run FTP + SAG / `ftp_sag` on SVAMP: 88.7 (266/300).
- [x] Fill the result table from `show_score`.
