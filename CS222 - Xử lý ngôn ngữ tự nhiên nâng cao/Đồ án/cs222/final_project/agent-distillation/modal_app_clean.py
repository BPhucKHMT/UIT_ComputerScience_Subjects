import json
import shutil
import subprocess
import time
from pathlib import Path

import modal
import requests

APP_NAME = "agent-distillation-reproduction"
app = modal.App(APP_NAME)

# Persistent cache for merged models and evaluation results.
volume = modal.Volume.from_name("agent-distillation-cache", create_if_missing=True)

REPO_DIR = "/root/agent-distillation"
CACHE_DIR = "/cache"
RESULTS_DIR = "/cache/results"
MERGED_DIR = "/cache/merged_models"
VLLM_PORT = 8000


# =========================
# Images
# =========================

cpu_image = (
    modal.Image.debian_slim(python_version="3.12")
    .apt_install("git")
    .pip_install("requests", "pyyaml")
)

gpu_image = (
    modal.Image.debian_slim(python_version="3.12")
    .apt_install("git")
    .pip_install(
        "torch",
        "transformers==4.53.3",
        "vllm==0.9.1",
        "peft",
        "accelerate",
        "safetensors",
        "requests",
        "pyyaml",
        "datasets",
    )
    .run_commands(
        "pip uninstall -y latex2sympy2 antlr4-python3-runtime || true",
        "pip install --no-cache-dir antlr4-python3-runtime==4.7.2 latex2sympy2",
        f"git clone https://github.com/Nardien/agent-distillation.git {REPO_DIR}",

        f"cd {REPO_DIR} && python - <<'PY'\n"
        "from pathlib import Path\n"
        "p = Path('pyproject.toml')\n"
        "text = p.read_text()\n"
        "text = text.replace('\"sympy==1.12\"', '\"sympy>=1.13.3\"')\n"
        "p.write_text(text)\n"
        "print('patched sympy dependency')\n"
        "PY",

        f"cd {REPO_DIR} && pip install -e '.[distill]'",
        "pip install --force-reinstall --no-cache-dir antlr4-python3-runtime==4.7.2 latex2sympy2",

        f"cd {REPO_DIR} && python - <<'PY'\n"
        "from pathlib import Path\n"
        "p = Path('exps_research/unified_framework/score_answers.py')\n"
        "text = p.read_text()\n"
        "old = 'models = [setup_scoring_model() for _ in range(max_workers)]'\n"
        "new = 'models = [None for _ in range(max_workers)] if task_type == \"math\" else [setup_scoring_model() for _ in range(max_workers)]'\n"
        "if old not in text:\n"
        "    raise RuntimeError('score_answers.py patch failed: target line not found')\n"
        "text = text.replace(old, new)\n"
        "p.write_text(text)\n"
        "print('patched score_answers.py: skip OpenAI judge setup for math')\n"
        "PY",
    )
)


# =========================
# Configs
# =========================

STUDENTS = {
    "qwen25_0_5b": {
        "base_model": "Qwen/Qwen2.5-0.5B-Instruct",
        "distill_lora": "agent-distillation/agent_distilled_Qwen2.5-0.5B-Instruct",
        "ftp_lora": "agent-distillation/agent_distilled_ftp_Qwen2.5-0.5B-Instruct",
        "distill_dir": f"{MERGED_DIR}/qwen25_0_5b_distill",
        "ftp_dir": f"{MERGED_DIR}/qwen25_0_5b_ftp",
    },
    "qwen25_1_5b": {
        "base_model": "Qwen/Qwen2.5-1.5B-Instruct",
        "distill_lora": "agent-distillation/agent_distilled_Qwen2.5-1.5B-Instruct",
        "ftp_lora": "agent-distillation/agent_distilled_ftp_Qwen2.5-1.5B-Instruct",
        "distill_dir": f"{MERGED_DIR}/qwen25_1_5b_distill",
        "ftp_dir": f"{MERGED_DIR}/qwen25_1_5b_ftp",
    },
    "qwen25_3b": {
        "base_model": "Qwen/Qwen2.5-3B-Instruct",
        "distill_lora": "agent-distillation/agent_distilled_Qwen2.5-3B-Instruct",
        "ftp_lora": "agent-distillation/agent_distilled_ftp_Qwen2.5-3B-Instruct",
        "distill_dir": f"{MERGED_DIR}/qwen25_3b_distill",
        "ftp_dir": f"{MERGED_DIR}/qwen25_3b_ftp",
    },
}

DATASETS = {
    "gsm_hard": {
        "path": "data_processor/math_dataset/test/gsm_hard_500_20250507.json",
        "task_type": "math",
    },
    "math": {
        "path": "data_processor/math_dataset/test/math_500_20250414.json",
        "task_type": "math",
    },
    "aime": {
        "path": "data_processor/math_dataset/test/aime_90_20250504.json",
        "task_type": "math",
    },
    "olymath": {
        "path": "data_processor/math_dataset/test/olymath_200_20250511.json",
        "task_type": "math",
    },
    "hotpotqa": {
        "path": "data_processor/qa_dataset/test/hotpotqa_500_20250422.json",
        "task_type": "fact",
    },
    "musique": {
        "path": "data_processor/qa_dataset/test/musique_500_20250504.json",
        "task_type": "fact",
    },
    "bamboogle": {
        "path": "data_processor/qa_dataset/test/bamboogle_125_20250507.json",
        "task_type": "fact",
    },
    "2wiki": {
        "path": "data_processor/qa_dataset/test/2wikimultihopqa_500_20250511.json",
        "task_type": "fact",
    },
    "svamp": {
        "path": "/cache/custom_datasets/svamp_test_eval.json",
        "task_type": "math",
    },
    "svamp_10": {
        "path": "/cache/custom_datasets/svamp_test_eval_10.json",
        "task_type": "math",
    },
}


# =========================
# Small tests
# =========================

@app.function(image=cpu_image, timeout=60 * 5)
def test_cpu_setup():
    import platform
    import sys

    print("[OK] CPU Modal function works.")
    print("Python:", sys.version)
    print("Platform:", platform.platform())
    return {"status": "ok", "python": sys.version}


@app.function(image=gpu_image, gpu="T4", timeout=60 * 5)
def test_gpu_cuda():
    import torch

    print("[INFO] torch:", torch.__version__)
    print("[INFO] cuda available:", torch.cuda.is_available())

    device = None
    if torch.cuda.is_available():
        device = torch.cuda.get_device_name(0)
        print("[INFO] device:", device)
        print("[INFO] memory GB:", torch.cuda.get_device_properties(0).total_memory / 1024**3)

    return {"cuda": torch.cuda.is_available(), "device": device}


@app.function(image=gpu_image, timeout=60 * 10)
def test_math_parser_import():
    import antlr4
    import latex2sympy2
    from latex2sympy2 import latex2sympy  # noqa: F401

    print("[OK] latex2sympy2 import works")
    print("[INFO] antlr4:", antlr4.__file__)
    print("[INFO] latex2sympy2:", latex2sympy2.__file__)
    return {"status": "ok"}


@app.function(image=gpu_image, gpu="L4", volumes={CACHE_DIR: volume}, timeout=60 * 12)
def test_vllm_l4():
    return _run_vllm_server_test(
        model_id="Qwen/Qwen2.5-1.5B-Instruct",
        max_model_len=4096,
    )


# =========================
# vLLM helpers
# =========================

def _tail_log(log_path: str | None, max_lines: int = 120) -> str:
    if not log_path:
        return ""

    p = Path(log_path)
    if not p.exists():
        return ""

    try:
        return "\n".join(p.read_text(errors="ignore").splitlines()[-max_lines:])
    except Exception as e:
        return f"[WARN] Could not read log file {p}: {e!r}"


def _wait_for_vllm(
    port: int,
    proc: subprocess.Popen,
    max_attempts: int = 60,
    sleep_sec: int = 10,
    log_path: str | None = None,
):
    url = f"http://127.0.0.1:{port}/v1/models"
    headers = {"Authorization": "Bearer token-abc"}

    for i in range(max_attempts):
        time.sleep(sleep_sec)
        print(f"[INFO] Checking vLLM readiness... attempt {i + 1}/{max_attempts}")

        try:
            r = requests.get(url, headers=headers, timeout=5)
            if r.status_code == 200:
                print("[SUCCESS] vLLM server is ready.")
                print(r.text[:1000])
                return r.json()
            print("[WAIT] status:", r.status_code, r.text[:300])

        except Exception as e:
            print("[WAIT]", repr(e))

        if proc.poll() is not None:
            print("[ERROR] vLLM process exited early.")
            print(_tail_log(log_path, max_lines=160))
            raise RuntimeError("vLLM failed to start.")

    print("[ERROR] vLLM did not become ready.")
    print(_tail_log(log_path, max_lines=160))
    raise TimeoutError("vLLM server did not become ready in time.")


def _start_vllm_server(model_id: str, max_model_len: int, log_name: str):
    cmd = [
        "python",
        "serve_vllm.py",
        "--model",
        model_id,
        "--port",
        str(VLLM_PORT),
        "--gpu-memory-utilization",
        "0.90",
        "--max-model-len",
        str(max_model_len),
    ]

    log_path = Path(RESULTS_DIR) / log_name
    log_path.parent.mkdir(parents=True, exist_ok=True)
    log_file = log_path.open("w", encoding="utf-8")

    print("[INFO] Starting vLLM server...")
    print("[INFO] model_id:", model_id)
    print("[INFO] max_model_len:", max_model_len)
    print("[CMD]", " ".join(cmd))
    print("[INFO] vLLM log:", log_path)

    proc = subprocess.Popen(
        cmd,
        cwd=REPO_DIR,
        stdout=log_file,
        stderr=subprocess.STDOUT,
        text=True,
        bufsize=1,
    )

    try:
        _wait_for_vllm(
            port=VLLM_PORT,
            proc=proc,
            max_attempts=60,
            sleep_sec=10,
            log_path=str(log_path),
        )
        return proc, log_file
    except Exception:
        print("[ERROR] vLLM failed during startup.")
        try:
            proc.terminate()
            proc.wait(timeout=30)
        except Exception:
            proc.kill()

        try:
            log_file.close()
        except Exception:
            pass

        raise


def _stop_process(proc: subprocess.Popen, log_file=None):
    print("[INFO] Stopping vLLM server...")
    proc.terminate()
    try:
        proc.wait(timeout=30)
    except subprocess.TimeoutExpired:
        proc.kill()

    if log_file is not None:
        try:
            log_file.close()
        except Exception:
            pass


def _run_vllm_server_test(model_id: str, max_model_len: int):
    proc, log_file = _start_vllm_server(
        model_id=model_id,
        max_model_len=max_model_len,
        log_name="vllm_test_server.log",
    )
    try:
        return {"status": "ok", "model_id": model_id, "max_model_len": max_model_len}
    finally:
        _stop_process(proc, log_file)


# =========================
# Model merging
# =========================

@app.function(image=gpu_image, gpu="A100", volumes={CACHE_DIR: volume}, timeout=60 * 60)
def merge_student(student_key: str, variant: str = "distill"):
    if student_key not in STUDENTS:
        raise ValueError(f"Unknown student_key: {student_key}. Available: {list(STUDENTS.keys())}")

    if variant not in {"distill", "ftp"}:
        raise ValueError("variant must be either 'distill' or 'ftp'")

    import torch
    from peft import PeftModel
    from transformers import AutoModelForCausalLM, AutoTokenizer

    cfg = STUDENTS[student_key]
    base_model = cfg["base_model"]

    if variant == "distill":
        lora_model = cfg["distill_lora"]
        output_dir = cfg["distill_dir"]
    else:
        lora_model = cfg["ftp_lora"]
        output_dir = cfg["ftp_dir"]

    print("[INFO] student_key:", student_key)
    print("[INFO] variant:", variant)
    print("[INFO] base_model:", base_model)
    print("[INFO] lora_model:", lora_model)
    print("[INFO] output_dir:", output_dir)

    print("[INFO] Loading tokenizer...")
    tokenizer = AutoTokenizer.from_pretrained(base_model, trust_remote_code=True)

    print("[INFO] Loading base model...")
    model = AutoModelForCausalLM.from_pretrained(
        base_model,
        torch_dtype=torch.float16,
        device_map="auto",
        trust_remote_code=True,
    )

    print("[INFO] Loading LoRA adapter...")
    model = PeftModel.from_pretrained(model, lora_model)

    print("[INFO] Merging LoRA into base model...")
    model = model.merge_and_unload()

    print("[INFO] Saving merged model...")
    model.save_pretrained(output_dir, safe_serialization=True)
    tokenizer.save_pretrained(output_dir)

    volume.commit()
    print("[DONE] Merged model saved to:", output_dir)

    return {"student_key": student_key, "variant": variant, "output_dir": output_dir}


@app.function(image=cpu_image, volumes={CACHE_DIR: volume}, timeout=60 * 5)
def list_merged_models():
    root = Path(MERGED_DIR)
    if not root.exists():
        print("[INFO] No merged models found.")
        return []

    models = []
    for p in sorted(root.iterdir()):
        if p.is_dir():
            print("[MODEL]", p)
            models.append(str(p))
    return models


# =========================
# Dataset / variant helpers
# =========================

def _create_mini_dataset(repo_dir: str, data_path: str, limit: int) -> str:
    if limit <= 0:
        return data_path

    src = Path(data_path) if str(data_path).startswith("/") else Path(repo_dir) / data_path
    dst = Path("/cache/tmp_datasets") / f"{src.stem}_{limit}.json"
    dst.parent.mkdir(parents=True, exist_ok=True)

    data = json.loads(src.read_text())

    if isinstance(data, list):
        mini = data[:limit]

    elif isinstance(data, dict):
        list_keys = [k for k, v in data.items() if isinstance(v, list)]
        if not list_keys:
            raise ValueError(f"Dataset dict contains no list field. Keys: {list(data.keys())}")

        preferred_keys = ["data", "examples", "instances", "samples", "test"]
        selected_key = next((k for k in preferred_keys if k in data and isinstance(data[k], list)), list_keys[0])

        mini = dict(data)
        mini[selected_key] = data[selected_key][:limit]
        print("[INFO] Using list field:", selected_key)

    else:
        raise TypeError(f"Unsupported dataset JSON type: {type(data)}")

    dst.write_text(json.dumps(mini, ensure_ascii=False, indent=2), encoding="utf-8")
    volume.commit()

    print(f"[INFO] Created mini dataset: {dst}")    
    return str(dst)


def _resolve_model_id(student_key: str, variant: str) -> tuple[str, int]:
    cfg = STUDENTS[student_key]

    mapping = {
        "base": (cfg["base_model"], 1),
        "distill": (cfg["distill_dir"], 1),
        "ftp": (cfg["ftp_dir"], 1),
        "distill_sag": (cfg["distill_dir"], 8),
        "ftp_sag": (cfg["ftp_dir"], 8),
    }

    if variant not in mapping:
        raise ValueError("variant must be one of: base, distill, ftp, distill_sag, ftp_sag")

    return mapping[variant]


def _validate_merged_model_exists(student_key: str, variant: str, model_id: str):
    if variant == "base":
        return

    if Path(model_id).exists():
        return

    required_merge_variant = "ftp" if "ftp" in variant else "distill"
    raise FileNotFoundError(
        f"Merged model not found: {model_id}\n"
        f"Please run:\n"
        f"modal run modal_app.py::merge_student --student-key {student_key} --variant {required_merge_variant}"
    )


# =========================
# Scoring helpers
# =========================

def _parse_bool_score(raw_score) -> bool:
    if isinstance(raw_score, bool):
        return raw_score
    if isinstance(raw_score, (int, float)):
        return raw_score == 1 or raw_score == 1.0
    if isinstance(raw_score, str):
        return raw_score.strip().lower() in {"1", "true", "correct", "yes"}
    return False


def _score_summary_from_scored_jsonl(scored_file: str, output_summary_path: str):
    """
    Recompute a clean score summary from the official *_scored.jsonl output.

    Critical fix:
    If a row has a generation error, it is always counted as incorrect.
    This avoids the observed repo issue where context-length errors can appear with score=True.
    """
    scored_file = Path(scored_file)
    output_summary_path = Path(output_summary_path)

    if not scored_file.exists():
        raise FileNotFoundError(f"Scored JSONL not found: {scored_file}")

    total = 0
    correct = 0
    error_count = 0
    corrected_false_from_error = 0

    with scored_file.open("r", encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if not line:
                continue

            row = json.loads(line)
            total += 1

            raw_score = row.get("score", False)
            is_correct = _parse_bool_score(raw_score)

            if row.get("error"):
                error_count += 1
                if is_correct:
                    corrected_false_from_error += 1
                is_correct = False

            correct += int(is_correct)

    accuracy = correct / total if total else 0.0

    summary = {
        "total_questions": total,
        "correct_answers": correct,
        "accuracy": accuracy,
        "error_count": error_count,
        "corrected_false_from_error": corrected_false_from_error,
        "scored_file": str(scored_file),
    }

    output_summary_path.parent.mkdir(parents=True, exist_ok=True)
    output_summary_path.write_text(json.dumps(summary, ensure_ascii=False, indent=2), encoding="utf-8")
    return summary


def _read_score_fields(data: dict):
    acc = (
        data.get("accuracy")
        or data.get("avg_score")
        or data.get("average_score")
        or data.get("score")
        or data.get("mean_score")
        or 0.0
    )

    correct = (
        data.get("correct_answers")
        or data.get("correct")
        or data.get("num_correct")
        or data.get("n_correct")
        or 0
    )

    total = (
        data.get("total_questions")
        or data.get("total")
        or data.get("num_examples")
        or data.get("total_scored")
        or data.get("n_total")
        or 0
    )

    acc_percent = acc * 100 if acc <= 1 else acc
    return acc_percent, correct, total


# =========================
# Main evaluation
# =========================

@app.function(image=gpu_image, gpu="A100", volumes={CACHE_DIR: volume}, timeout=60 * 60 * 3)
def run_eval(
    student_key: str,
    dataset_key: str,
    variant: str = "base",
    limit: int = 10,
    max_model_len: int = 16384,
    max_tokens: int = 1024,
    max_steps: int = 5,
):
    if student_key not in STUDENTS:
        raise ValueError(f"Unknown student_key: {student_key}. Available: {list(STUDENTS.keys())}")

    if dataset_key not in DATASETS:
        raise ValueError(f"Unknown dataset_key: {dataset_key}. Available: {list(DATASETS.keys())}")

    dataset_cfg = DATASETS[dataset_key]
    data_path = dataset_cfg["path"]
    task_type = dataset_cfg["task_type"]

    model_id, n = _resolve_model_id(student_key, variant)
    _validate_merged_model_exists(student_key, variant, model_id)

    eval_data_path = _create_mini_dataset(REPO_DIR, data_path, limit)
    suffix = f"{student_key}_{variant}_{dataset_key}_{limit if limit > 0 else 'full'}"
    output_dir = Path(RESULTS_DIR) / suffix
    output_dir.mkdir(parents=True, exist_ok=True)

    print("[INFO] Evaluation config")
    print("[INFO] student_key:", student_key)
    print("[INFO] dataset_key:", dataset_key)
    print("[INFO] task_type:", task_type)
    print("[INFO] variant:", variant)
    print("[INFO] model_id:", model_id)
    print("[INFO] n:", n)
    print("[INFO] data_path:", eval_data_path)
    print("[INFO] max_model_len:", max_model_len)
    print("[INFO] max_tokens:", max_tokens)
    print("[INFO] max_steps:", max_steps)
    print("[INFO] suffix:", suffix)

    proc, vllm_log_file = _start_vllm_server(
        model_id=model_id,
        max_model_len=max_model_len,
        log_name=f"{suffix}_vllm_server.log",
    )
    if variant in {"distill_sag", "ftp_sag"}:
        temperature = 0.4
        top_p = 0.8
    else:
        temperature = 0.0
        top_p = 1.0
    try:
        cmd = [
            "python",
            "-m",
            "exps_research.unified_framework.run_experiment",
            "--experiment_type",
            "agent",
            "--task_type",
            task_type,
            "--data_path",
            eval_data_path,
            "--model_type",
            "vllm",
            "--model_id",
            model_id,
            "--use_single_endpoint",
            "--n",
            str(n),
            "--temperature",
            str(temperature),
            "--top_p",
            str(top_p),
            "--max_tokens",
            str(max_tokens),
            "--max_steps",
            str(max_steps),
            "--verbose",
            "--suffix",
            suffix,
        ]

        log_path = output_dir / "run.log"

        print("[CMD]", " ".join(cmd))
        print("[INFO] Streaming evaluation logs live...")
        print("[INFO] Log file:", log_path)

        with log_path.open("w", encoding="utf-8") as f:
            proc_eval = subprocess.Popen(
                cmd,
                cwd=REPO_DIR,
                text=True,
                stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT,
                bufsize=1,
            )

            assert proc_eval.stdout is not None

            for line in proc_eval.stdout:
                print(line, end="")
                f.write(line)
                f.flush()

            return_code = proc_eval.wait()

        repo_logs_dir = Path(REPO_DIR) / "logs"
        cached_repo_logs = output_dir / "repo_logs"

        if repo_logs_dir.exists():
            if cached_repo_logs.exists():
                shutil.rmtree(cached_repo_logs)
            shutil.copytree(repo_logs_dir, cached_repo_logs)
            print("[INFO] Copied repo logs to:", cached_repo_logs)

        scored_files = list(cached_repo_logs.rglob("*_scored.jsonl"))
        score_summary = None

        if scored_files:
            latest_scored = max(scored_files, key=lambda p: p.stat().st_mtime)
            score_summary = _score_summary_from_scored_jsonl(
                scored_file=str(latest_scored),
                output_summary_path=str(output_dir / "score_summary.json"),
            )

            acc = score_summary["accuracy"]
            correct = score_summary["correct_answers"]
            total = score_summary["total_questions"]
            error_count = score_summary["error_count"]
            corrected = score_summary["corrected_false_from_error"]

            print("──────────────────────── SCORE SUMMARY ────────────────────────")
            print(f"Dataset: {dataset_key}")
            print(f"Variant: {variant}")
            print(f"Accuracy: {acc * 100:.1f}")
            print(f"Correct: {correct}/{total}")
            print(f"Generation errors: {error_count}")
            print(f"Corrected false positives from errors: {corrected}")
            print("───────────────────────────────────────────────────────────────")

        else:
            print("[WARN] No *_scored.jsonl found. No score_summary.json was written.")

        volume.commit()

        if return_code != 0:
            if score_summary is not None:
                print("[WARN] run_experiment returned non-zero, but scored output exists.")
                print("[WARN] Results were saved. Check run.log for details.")
            else:
                raise RuntimeError(f"Evaluation failed with return code {return_code}")

        print("[DONE] Evaluation finished.")
        print("[INFO] Output dir:", output_dir)

        return {
            "student_key": student_key,
            "dataset_key": dataset_key,
            "task_type": task_type,
            "variant": variant,
            "limit": limit,
            "output_dir": str(output_dir),
            "score_summary": score_summary,
        }

    finally:
        _stop_process(proc, vllm_log_file)


# =========================
# Result utilities
# =========================

@app.function(image=cpu_image, volumes={CACHE_DIR: volume}, timeout=60 * 5)
def list_results():
    results_dir = Path(RESULTS_DIR)
    if not results_dir.exists():
        print("[INFO] No results found.")
        return []

    runs = []
    for p in sorted(results_dir.iterdir()):
        if p.is_dir():
            score = p / "score_summary.json"
            status = "score" if score.exists() else "no-score"
            print(f"[RESULT] {p.name} ({status})")
            runs.append(p.name)

    return runs


@app.function(image=cpu_image, volumes={CACHE_DIR: volume}, timeout=60 * 5)
def show_result_log(result_name: str, tail_lines: int = 200):
    log_file = Path(RESULTS_DIR) / result_name / "run.log"
    if not log_file.exists():
        raise FileNotFoundError(f"Log not found: {log_file}")

    lines = log_file.read_text(errors="ignore").splitlines()
    print("\n".join(lines[-tail_lines:]))

    return {"result_name": result_name, "num_lines": len(lines), "log_file": str(log_file)}


@app.function(image=cpu_image, volumes={CACHE_DIR: volume}, timeout=60 * 5)
def show_score(result_name: str):
    score_file = Path(RESULTS_DIR) / result_name / "score_summary.json"
    if not score_file.exists():
        raise FileNotFoundError(f"Score summary not found: {score_file}")

    data = json.loads(score_file.read_text(encoding="utf-8"))
    acc_percent, correct, total = _read_score_fields(data)

    print("Result:", result_name)
    print(f"Accuracy: {acc_percent:.1f}")
    print(f"Correct: {correct}/{total}")
    print(f"Generation errors: {data.get('error_count', 0)}")
    print(f"Corrected false positives from errors: {data.get('corrected_false_from_error', 0)}")
    print("Raw keys:", list(data.keys()))

    return data


@app.function(image=cpu_image, volumes={CACHE_DIR: volume}, timeout=60 * 5)
def summarize_scores(student_key: str, variant: str, limit: int = 0):
    results_dir = Path(RESULTS_DIR)
    rows = []

    for dataset_key in DATASETS.keys():
        suffix = f"{student_key}_{variant}_{dataset_key}_{limit if limit > 0 else 'full'}"
        score_file = results_dir / suffix / "score_summary.json"

        if not score_file.exists():
            rows.append({
                "dataset": dataset_key,
                "status": "MISSING",
                "accuracy": None,
                "correct": None,
                "total": None,
                "result_name": suffix,
            })
            continue

        try:
            data = json.loads(score_file.read_text(encoding="utf-8"))
            acc_percent, correct, total = _read_score_fields(data)

            rows.append({
                "dataset": dataset_key,
                "status": "OK",
                "accuracy": acc_percent,
                "correct": correct,
                "total": total,
                "errors": data.get("error_count", 0),
                "corrected": data.get("corrected_false_from_error", 0),
                "result_name": suffix,
            })

        except Exception as e:
            rows.append({
                "dataset": dataset_key,
                "status": "ERROR",
                "accuracy": None,
                "correct": None,
                "total": None,
                "result_name": suffix,
                "error": repr(e),
            })

    print("Dataset scores")
    print("--------------")
    for row in rows:
        dataset_key = row["dataset"]

        if row["status"] == "MISSING":
            print(f"{dataset_key}: MISSING")
        elif row["status"] == "ERROR":
            print(f"{dataset_key}: ERROR - {row.get('error')}")
        else:
            print(
                f"{dataset_key}: {row['accuracy']:.1f} "
                f"({row['correct']}/{row['total']}), "
                f"errors={row['errors']}, corrected={row['corrected']}"
            )

    return rows


@app.function(
    image=cpu_image,
    volumes={"/cache": volume},
    timeout=60 * 5,
)
def inspect_scored_rows(result_name: str, mode: str = "correct", n: int = 20):
    """
    Inspect scored rows from *_scored.jsonl.

    mode:
      - correct: show rows with score=True and no generation error
      - error: show rows with generation error
      - raw_correct: show rows with score=True, including error rows
      - all: show first n rows
    """
    import json
    from pathlib import Path

    result_dir = Path("/cache/results") / result_name
    if not result_dir.exists():
        raise FileNotFoundError(f"Result dir not found: {result_dir}")

    scored_files = list(result_dir.rglob("*_scored.jsonl"))
    if not scored_files:
        raise FileNotFoundError(f"No *_scored.jsonl found under {result_dir}")

    scored_file = max(scored_files, key=lambda p: p.stat().st_mtime)
    print("[INFO] Reading:", scored_file)

    selected = []
    total = 0
    raw_correct = 0
    corrected_correct = 0
    error_count = 0

    with scored_file.open("r", encoding="utf-8") as f:
        for line in f:
            if not line.strip():
                continue

            row = json.loads(line)
            total += 1

            has_error = bool(row.get("error"))
            raw_score = row.get("score", False)

            if isinstance(raw_score, bool):
                is_raw_correct = raw_score
            elif isinstance(raw_score, (int, float)):
                is_raw_correct = raw_score == 1 or raw_score == 1.0
            elif isinstance(raw_score, str):
                is_raw_correct = raw_score.strip().lower() in {"1", "true", "correct", "yes"}
            else:
                is_raw_correct = False

            is_corrected_correct = is_raw_correct and not has_error

            raw_correct += int(is_raw_correct)
            corrected_correct += int(is_corrected_correct)
            error_count += int(has_error)

            keep = False
            if mode == "correct":
                keep = is_corrected_correct
            elif mode == "error":
                keep = has_error
            elif mode == "raw_correct":
                keep = is_raw_correct
            elif mode == "all":
                keep = True
            else:
                raise ValueError("mode must be one of: correct, error, raw_correct, all")

            if keep and len(selected) < n:
                selected.append(row)

    print("[SUMMARY]")
    print("Total rows:", total)
    print("Raw correct:", raw_correct)
    print("Corrected correct:", corrected_correct)
    print("Generation errors:", error_count)

    for i, row in enumerate(selected, start=1):
        print("=" * 100)
        print(f"ROW {i}")
        print("Keys:", list(row.keys()))
        print("Has error:", bool(row.get("error")))
        print("Score:", row.get("score"))

        for key in [
            "question",
            "generated_answer",
            "true_answer",
            "error",
            "explanation",
        ]:
            if key in row:
                print(f"\n[{key}]")
                print(str(row[key])[:2000])

    return {
        "result_name": result_name,
        "mode": mode,
        "total": total,
        "raw_correct": raw_correct,
        "corrected_correct": corrected_correct,
        "generation_errors": error_count,
        "shown": len(selected),
    }


@app.function(
    image=gpu_image,
    volumes={CACHE_DIR: volume},
    timeout=60 * 10,
)
def prepare_svamp_test_dataset(limit: int = 0):
    """
    Convert ONLY the test split of ChilleD/SVAMP.

    Output files:
      1. /cache/custom_datasets/svamp_test_eval.json
         - used for model evaluation
         - contains question + answer only
         - does NOT contain Equation

      2. /cache/custom_datasets/svamp_test_metadata.json
         - used only for EDA/debugging
         - contains Body, Question, Equation, Answer, Type
         - NOT passed to run_eval
    """
    import json
    from pathlib import Path
    from datasets import load_dataset

    output_dir = Path("/cache/custom_datasets")
    output_dir.mkdir(parents=True, exist_ok=True)

    print("[INFO] Loading ChilleD/SVAMP from Hugging Face...")
    ds = load_dataset("ChilleD/SVAMP")

    print("[INFO] Available splits:", list(ds.keys()))

    if "test" not in ds:
        raise ValueError(
            f"ChilleD/SVAMP does not contain a 'test' split. "
            f"Available splits: {list(ds.keys())}"
        )

    data = ds["test"]

    print("[INFO] Using split: test")
    print("[INFO] Columns:", data.column_names)
    print("[INFO] Num rows:", len(data))

    eval_rows = []
    metadata_rows = []

    for i, ex in enumerate(data):
        sample_id = str(ex.get("ID") or ex.get("id") or f"svamp-test-{i}")

        # Main input for the model.
        # We use question_concat because it already combines Body + Question.
        question = (
            ex.get("question_concat")
            or ex.get("Question_concat")
            or ex.get("question_concat".capitalize())
            or ""
        )

        # Ground-truth answer for evaluation only.
        answer = ex.get("Answer") or ex.get("answer") or ""

        question = str(question).strip()
        answer = str(answer).strip()

        if not question:
            print(f"[WARN] Skip row {i}: missing question_concat")
            continue

        if answer == "":
            print(f"[WARN] Skip row {i}: missing Answer")
            continue

        # This file is passed to run_eval.
        # IMPORTANT:
        # - Model should only receive `question`.
        # - `answer` is used by the evaluator after generation.
        # - Do not include Equation here to avoid leaking solution steps.
        eval_item = {
            "id": sample_id,
            "question": question,
            "answer": answer,
            "source": "ChilleD/SVAMP",
            "split": "test",
        }

        # This file is only for EDA/debugging.
        # It is NOT used by run_eval.
        metadata_item = {
            "id": sample_id,
            "Body": ex.get("Body"),
            "Question": ex.get("Question"),
            "question_concat": ex.get("question_concat"),
            "Equation": ex.get("Equation"),
            "Answer": ex.get("Answer"),
            "Type": ex.get("Type"),
            "source": "ChilleD/SVAMP",
            "split": "test",
        }

        eval_rows.append(eval_item)
        metadata_rows.append(metadata_item)

    if limit and limit > 0:
        eval_rows = eval_rows[:limit]
        metadata_rows = metadata_rows[:limit]
        eval_path = output_dir / f"svamp_test_eval_{limit}.json"
        metadata_path = output_dir / f"svamp_test_metadata_{limit}.json"
    else:
        eval_path = output_dir / "svamp_test_eval.json"
        metadata_path = output_dir / "svamp_test_metadata.json"

    eval_payload = {
    "examples": eval_rows
    }

    eval_path.write_text(
        json.dumps(eval_payload, ensure_ascii=False, indent=2),
        encoding="utf-8",
    )

    metadata_path.write_text(
        json.dumps(metadata_rows, ensure_ascii=False, indent=2),
        encoding="utf-8",
    )

    volume.commit()

    print("[DONE] Saved eval file:", eval_path)
    print("[DONE] Saved metadata file:", metadata_path)
    print("[INFO] Num converted rows:", len(eval_rows))

    if eval_rows:
        print("\n[SANITIZED SAMPLE USED FOR MODEL]")
        print(json.dumps(eval_rows[0], ensure_ascii=False, indent=2)[:2000])

    if metadata_rows:
        print("\n[METADATA SAMPLE - NOT USED FOR MODEL]")
        safe_meta = dict(metadata_rows[0])
        safe_meta["Equation"] = "[HIDDEN_IN_LOG]"
        safe_meta["Answer"] = "[HIDDEN_IN_LOG]"
        print(json.dumps(safe_meta, ensure_ascii=False, indent=2)[:2000])

    return {
        "eval_path": str(eval_path),
        "metadata_path": str(metadata_path),
        "num_rows": len(eval_rows),
        "split": "test",
        "columns": list(data.column_names),
    }

@app.local_entrypoint()
def main():
    print("Available commands:")
    print("  modal run modal_app.py::test_cpu_setup")
    print("  modal run modal_app.py::test_gpu_cuda")
    print("  modal run modal_app.py::test_math_parser_import")
    print("  modal run modal_app.py::test_vllm_l4")
    print("  modal run modal_app.py::merge_student --student-key qwen25_1_5b --variant distill")
    print("  modal run modal_app.py::list_merged_models")
    print("  modal run modal_app.py::run_eval --student-key qwen25_1_5b --dataset-key gsm_hard --variant base --limit 10")
    print("  modal run modal_app.py::run_eval --student-key qwen25_1_5b --dataset-key gsm_hard --variant distill --limit 10")
    print("  modal run modal_app.py::show_score --result-name qwen25_1_5b_base_gsm_hard_10")
