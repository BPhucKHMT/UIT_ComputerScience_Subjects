# Tóm tắt dự án `agent-distillation`

## 1) Dự án này là gì?
`agent-distillation` là mã nguồn phục vụ nghiên cứu **chưng cất (distillation) LLM agent lớn** thành **mô hình nhỏ hơn** nhưng vẫn giữ được hành vi agentic (gọi tool, suy luận nhiều bước, dùng retrieval/code).

- Dựa trên `smolagents` (v1.13.0.dev0)
- Gắn với paper: *Distilling LLM Agents into Small Models with Retrieval and Code Tools*
- Mục tiêu chính:
  - Thu thập trajectory từ teacher agent
  - Fine-tune student model (SFT + LoRA)
  - Đánh giá trên benchmark QA + Math

---

## 2) Thành phần chính trong repo

### Thư mục/cụm chức năng
- `src/smolagents/`
  - Core library agent (agent, tools, models, executor, memory, CLI...)
  - Đây là phần lõi kế thừa/mở rộng từ smolagents.

- `scripts/`
  - `scripts/inference/`: chạy teacher, chạy student, serve model
  - `scripts/training/`: train agent student

- `exps_research/`
  - Framework thí nghiệm nghiên cứu (unified framework, train utils, configs)
  - Có các hướng như prefix-based reasoning.

- `data_processor/`
  - Dữ liệu train/test cho QA và Math.

- `search/`
  - Retriever server/utilities (theo Search-R1), dùng trong setup có retrieval.

- `examples/`
  - Script demo chạy nhanh agent đã distill (`quick_start.py`, `test_small_agent.py`).

---

## 3) Pipeline distillation (quan trọng nhất)

### Bước A — Generate teacher trajectories
- Script: `scripts/inference/run_agent_teacher_train.sh`
- Chạy teacher model (mặc định Qwen2.5-32B-Instruct), có thể bật:
  - web search hoặc retriever server
  - prefix memory
- Kết quả: log/trajectory để dùng train student.

### Bước B — Train student agent
- Script: `scripts/training/train_agent.sh`
- Gọi vào SFT pipeline trong `exps_research/scripts_train/finetune_sft_agent.sh`
- Dùng dataset trajectory từ Hugging Face (`agent-distillation/..._agent_trajectories_2k`).

### Bước C — Evaluate student
- Script: `scripts/inference/run_agent_student.sh`
- Serve nhiều vLLM endpoint + retriever server, sau đó chạy benchmark đa bộ dữ liệu (QA/Math).

---

## 4) Cách chạy nhanh (quickstart)

### Cài đặt
```bash
conda create -n agents python=3.12
conda activate agents
pip install -e .[distill]
```

### Demo agent distill (không cần retriever setup đầy đủ)
```bash
bash scripts/inference/serve_slm_no_retriever.sh
# terminal khác:
python examples/quick_start.py
```

---

## 5) Công nghệ và phụ thuộc chính
- Python >= 3.10
- `torch`, `transformers`, `trl`, `peft`, `vllm`, `openai`
- Tooling: `ruff`, `pytest`
- Retrieval stack (tuỳ chọn): `pyserini`, `faiss`, fastapi/uvicorn

`pyproject.toml` cho thấy package name là `smolagents` và mở rộng thêm extra `distill` để chạy pipeline nghiên cứu.

---

## 6) Điểm nổi bật kỹ thuật
- Agent chạy theo kiểu **code-based actions** (CodeAgent)
- Có hỗ trợ tool retrieval/search và code execution
- Có cấu hình inference với **self-consistent action generation** (n > 1, temperature)
- Script orchestration có cleanup process, quản lý nhiều GPU/vLLM ports

---

## 7) Khi nào dùng repo này?
Phù hợp khi bạn muốn:
- Nghiên cứu distillation hành vi agent từ model lớn xuống model nhỏ
- Tái lập benchmark QA + Math trong paper
- Mở rộng hướng retrieval-augmented agent hoặc prefix reasoning

---

## 8) Lưu ý vận hành
- Một số script mặc định giả định có **nhiều GPU** (README ghi 4 GPUs)
- Benchmark factual có thể cần OpenAI key (LLM-as-a-judge)
- Math evaluation chính xác cần cài đúng `latex2sympy` theo hướng dẫn README
- Nếu dùng retriever đầy đủ, cần setup thêm môi trường và index dữ liệu Wikipedia

---

## 9) Tóm tắt ngắn gọn
Đây là repo nghiên cứu end-to-end cho bài toán **distill LLM agent**:
1. lấy dữ liệu hành vi từ teacher,  
2. huấn luyện student bằng SFT/LoRA,  
3. đánh giá trên benchmark có retrieval/tool-use,  
trên nền smolagents + vLLM với script orchestration khá đầy đủ để tái lập thí nghiệm.
