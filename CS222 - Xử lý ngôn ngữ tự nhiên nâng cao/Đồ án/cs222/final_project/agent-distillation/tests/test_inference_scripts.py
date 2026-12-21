from pathlib import Path


INFERENCE_SCRIPTS = [
    Path("scripts/inference/serve_slm_no_retriever.sh"),
    Path("scripts/inference/serve_slm.sh"),
    Path("scripts/inference/serve_llm.sh"),
    Path("scripts/inference/run_agent_teacher_test.sh"),
    Path("scripts/inference/run_agent_teacher_train.sh"),
    Path("scripts/inference/run_cot_student.sh"),
]


def test_cleanup_kill_commands_ignore_empty_pid_lists() -> None:
    for script in INFERENCE_SCRIPTS:
        contents = script.read_text(encoding="utf-8")
        assert "xargs kill" not in contents, f"{script} should use xargs -r kill"
