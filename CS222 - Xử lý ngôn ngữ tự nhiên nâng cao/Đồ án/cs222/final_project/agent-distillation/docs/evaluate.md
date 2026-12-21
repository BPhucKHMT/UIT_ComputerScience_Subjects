# Evaluation Tracker

Updated: 2026-05-18 20:01 +07

This file tracks the benchmark run for `Qwen2.5-3B-Instruct` with Modal.

## Target Table

Legend:

- `-`: not completed / no score recorded yet
- `running?`: may still be running in an open terminal; verify with `list_results`
- `no-score`: result folder exists, but `score_summary.json` is missing

| Model | Method | HotPotQA | MATH500 | MuSiQue | Bamboogle | 2WikiQA | GSM-Hard | AIME | OlymMATH | Avg |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Qwen2.5-3B-Instruct | Prompting | - | 31.6 | - | - | - | 27.6 | 4.4 | 2.0 | - |
| Qwen2.5-3B-Instruct | Distill | - | 54.8 | - | - | - | 64.8 | 8.9 | 2.0 | - |
| Qwen2.5-3B-Instruct | FTP | - | 55.2 | - | - | - | 64.4 | 7.8 | 5.5 | - |
| Qwen2.5-3B-Instruct | SAG | - | 55.8 | - | - | - | 65.4 | 7.8 | 3.5 | - |
| Qwen2.5-3B-Instruct | FTP + SAG | - | 55.8 | - | - | - | 64.4 | 7.8 | 6 | - |

## Current Observed State

Last observed Modal results from `list_results`:

```text
qwen25_3b_base_aime_full          (score)
qwen25_3b_base_gsm_hard_full      (score)
qwen25_3b_base_math_full          (score)
qwen25_3b_base_olymath_full       (score)
qwen25_3b_distill_aime_full       (score)
qwen25_3b_distill_gsm_hard_full   (score)
qwen25_3b_distill_math_full       (score)
qwen25_3b_distill_olymath_full    (no-score)
qwen25_3b_distill_sag_math_full   (score)
qwen25_3b_distill_sag_olymath_full (score)
qwen25_3b_ftp_aime_full           (score)
qwen25_3b_ftp_gsm_hard_full       (score)
qwen25_3b_ftp_math_full           (score)
qwen25_3b_ftp_olymath_full        (score)
qwen25_3b_ftp_sag_aime_full       (score)
qwen25_3b_ftp_sag_gsm_hard_full   (score)
qwen25_3b_ftp_sag_math_full       (score)
qwen25_3b_ftp_sag_olymath_full    (no-score)
```

Latest refresh at 2026-05-18 20:01 +07 found:
- `qwen25_3b_distill_aime_full`: 8.9 (8/90), errors=0, corrected=0.
- `qwen25_3b_ftp_sag_math_full`: 55.8 (279/500), errors=0, corrected=0.
- New `no-score` run appeared: `qwen25_3b_distill_olymath_full`.

Interpretation:

- `Prompting` / `base` finished all math datasets.
- `FTP` on `GSM-Hard` completed with score `64.4`.
- `FTP` on `AIME` completed with score `7.8`.
- `FTP` finished all math datasets.
- `FTP + SAG` on `GSM-Hard` completed with score `64.4`.
- `FTP + SAG` on `AIME` completed with score `7.8`.
- `Distill` on `GSM-Hard` completed with score `64.8`; `MATH500` completed with score `54.8`; `AIME` completed with score `8.9`; `OlymMATH` is currently `no-score`.
- `SAG` (`distill_sag`) on `MATH500` completed with score `55.8`; `OlymMATH` completed with score `3.5`.
- `FTP + SAG` on `MATH500` completed with score `55.8`; `OlymMATH` is currently `no-score`.
- No completed scores have been recorded yet for factual QA datasets.

Score summaries from `summarize_scores`:

```text
base:
  gsm_hard: 27.6 (138/500), errors=0, corrected=0
  math: 31.6 (158/500), errors=2, corrected=2
  aime: 4.4 (4/90), errors=0, corrected=0
  olymath: 2.0 (4/200), errors=0, corrected=0

ftp:
  gsm_hard: 64.4 (322/500), errors=0, corrected=0
  math: 55.2 (276/500), errors=1, corrected=1
  aime: 7.8 (7/90), errors=1, corrected=1
  olymath: 5.5 (11/200), errors=1, corrected=1

distill:
  gsm_hard: 64.8 (324/500), errors=0, corrected=0
  math: 54.8 (274/500), errors=1, corrected=1
  aime: 8.9 (8/90), errors=0, corrected=0
  olymath: MISSING

distill_sag:
  math: 55.8 (279/500), errors=1, corrected=1
  olymath: 3.5 (7/200), errors=1, corrected=1

ftp_sag:
  gsm_hard: 64.4 (322/500), errors=0, corrected=0
  math: 55.8 (279/500), errors=0, corrected=0
  aime: 7.8 (7/90), errors=1, corrected=1
  olymath: MISSING
```

If another terminal is still running, the status may have advanced after this note. Verify with:

```bash
modal run modal_app.py::list_results
```

## Method Mapping

| Paper/table method | Modal variant | Notes |
|---|---|---|
| Prompting | `base` | Original Qwen model, no merge needed |
| Distill | `distill` | Needs merged `distill` checkpoint |
| FTP | `ftp` | Needs merged `ftp` checkpoint |
| SAG | `distill_sag` | Uses merged `distill`, inference `n=2` |
| FTP + SAG | `ftp_sag` | Uses merged `ftp`, inference `n=2` |

## Dataset Mapping

| Table column | Modal dataset key |
|---|---|
| HotPotQA | `hotpotqa` |
| MATH500 | `math` |
| MuSiQue | `musique` |
| Bamboogle | `bamboogle` |
| 2WikiQA | `2wiki` |
| GSM-Hard | `gsm_hard` |
| AIME | `aime` |
| OlymMATH | `olymath` |

## Math Dataset Commands

Use these blocks in separate terminals if needed. Do not run the same dataset + variant pair twice at the same time, because it writes to the same result folder.

### GSM-Hard

`FTP` and `FTP + SAG` already completed on GSM-Hard, so this block skips `ftp` and `ftp_sag`.

```bash
for variant in base distill distill_sag; do
  modal run modal_app.py::run_eval \
    --student-key qwen25_3b \
    --dataset-key gsm_hard \
    --variant $variant \
    --limit 0 \
    --max-model-len 16384 \
    --max-tokens 1024 \
    --max-steps 5
done
```

### MATH500

```bash
for variant in base distill ftp distill_sag ftp_sag; do
  modal run modal_app.py::run_eval \
    --student-key qwen25_3b \
    --dataset-key math \
    --variant $variant \
    --limit 0 \
    --max-model-len 16384 \
    --max-tokens 1024 \
    --max-steps 5
done
```

### AIME

```bash
for variant in base distill ftp distill_sag ftp_sag; do
  modal run modal_app.py::run_eval \
    --student-key qwen25_3b \
    --dataset-key aime \
    --variant $variant \
    --limit 0 \
    --max-model-len 16384 \
    --max-tokens 1024 \
    --max-steps 5
done
```

### OlymMATH

```bash
for variant in base distill ftp distill_sag ftp_sag; do
  modal run modal_app.py::run_eval \
    --student-key qwen25_3b \
    --dataset-key olymath \
    --variant $variant \
    --limit 0 \
    --max-model-len 16384 \
    --max-tokens 1024 \
    --max-steps 5
done
```

These math commands cover:

```text
GSM-Hard, MATH500, AIME, OlymMATH
```

They do not cover factual QA: `HotPotQA`, `MuSiQue`, `Bamboogle`, `2WikiQA`.

## HotPotQA Commands

HotPotQA uses dataset key `hotpotqa`. Run this if you want the same Qwen 3B config for all methods on HotPotQA:

```bash
modal run modal_app.py::run_eval --student-key qwen25_3b --dataset-key hotpotqa --variant base --limit 0 --max-model-len 16384 --max-tokens 1024 --max-steps 5
modal run modal_app.py::run_eval --student-key qwen25_3b --dataset-key hotpotqa --variant distill --limit 0 --max-model-len 16384 --max-tokens 1024 --max-steps 5
modal run modal_app.py::run_eval --student-key qwen25_3b --dataset-key hotpotqa --variant ftp --limit 0 --max-model-len 16384 --max-tokens 1024 --max-steps 5
modal run modal_app.py::run_eval --student-key qwen25_3b --dataset-key hotpotqa --variant distill_sag --limit 0 --max-model-len 16384 --max-tokens 1024 --max-steps 5
modal run modal_app.py::run_eval --student-key qwen25_3b --dataset-key hotpotqa --variant ftp_sag --limit 0 --max-model-len 16384 --max-tokens 1024 --max-steps 5
```

Short loop version:

```bash
for variant in base distill ftp distill_sag ftp_sag; do
  modal run modal_app.py::run_eval \
    --student-key qwen25_3b \
    --dataset-key hotpotqa \
    --variant $variant \
    --limit 0 \
    --max-model-len 16384 \
    --max-tokens 1024 \
    --max-steps 5
done
```

Expected result names:

```text
qwen25_3b_base_hotpotqa_full
qwen25_3b_distill_hotpotqa_full
qwen25_3b_ftp_hotpotqa_full
qwen25_3b_distill_sag_hotpotqa_full
qwen25_3b_ftp_sag_hotpotqa_full
```

Note: HotPotQA is a factual QA dataset. The README says factual QA may require an OpenAI judge/API key to follow the original paper protocol.

## Checklist

- [x] Use `modal_app.py` as the Modal entrypoint.
- [x] Target model: `qwen25_3b`.
- [x] Run/observe at least one `GSM-Hard` result.
- [x] Finish Prompting/base on all math datasets: `gsm_hard`, `math`, `aime`, `olymath`.
- [x] Finish FTP on all math datasets: `gsm_hard`, `math`, `aime`, `olymath`.
- [x] Record `FTP` on `GSM-Hard` as `64.4`.
- [x] Record `FTP` on `MATH500` as `55.2`.
- [x] Record `FTP` on `AIME` as `7.8`.
- [x] Record `FTP` on `OlymMATH` as `5.5`.
- [x] Record `Distill` on `GSM-Hard` as `64.8`.
- [x] Record `Distill` on `MATH500` as `54.8`.
- [x] Record `Distill` on `AIME` as `8.9`.
- [x] Record `SAG` on `MATH500` as `55.8`.
- [x] Record `SAG` on `OlymMATH` as `3.5`.
- [x] Record `FTP + SAG` on `GSM-Hard` as `64.4`.
- [x] Record `FTP + SAG` on `MATH500` as `55.8`.
- [x] Record `FTP + SAG` on `AIME` as `7.8`.
- [ ] Re-check `qwen25_3b_distill_olymath_full` because it is currently `no-score`.
- [ ] Re-check `qwen25_3b_ftp_sag_olymath_full` because it is currently `no-score`.
- [ ] Run/finish Distill configs: `gsm_hard`, `math`, `aime`, `olymath`.
- [ ] Run/finish SAG configs: `gsm_hard`, `math`, `aime`, `olymath`.
- [ ] Finish FTP remaining score outputs: `math`, `olymath`.
- [ ] Finish FTP + SAG remaining math datasets: `math`, `aime`, `olymath`.
- [ ] Run HotPotQA: `base`.
- [ ] Run HotPotQA: `distill`.
- [ ] Run HotPotQA: `ftp`.
- [ ] Run HotPotQA: `distill_sag`.
- [ ] Run HotPotQA: `ftp_sag`.
- [ ] Run remaining factual QA datasets if needed: `musique`, `bamboogle`, `2wiki`.
- [ ] Summarize scores for all variants.
- [ ] Fill the final table and compute `Avg`.

## Useful Status Commands

List result folders:

```bash
modal run modal_app.py::list_results
```

Show one score:

```bash
modal run modal_app.py::show_score --result-name qwen25_3b_ftp_gsm_hard_full
```

Inspect no-score logs:

```bash
modal run modal_app.py::show_result_log --result-name qwen25_3b_base_gsm_hard_full --tail-lines 200
modal run modal_app.py::show_result_log --result-name qwen25_3b_ftp_sag_gsm_hard_full --tail-lines 200
```

Summarize all datasets for each variant:

```bash
for variant in base distill ftp distill_sag ftp_sag; do
  modal run modal_app.py::summarize_scores --student-key qwen25_3b --variant $variant --limit 0
done
```
