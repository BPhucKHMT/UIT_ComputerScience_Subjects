import tomllib
from pathlib import Path


def _project_dependencies(extra: str) -> list[str]:
    pyproject = tomllib.loads(Path("pyproject.toml").read_text(encoding="utf-8"))
    return pyproject["project"]["optional-dependencies"][extra]


def test_distill_extra_pins_transformers_for_vllm_0_8() -> None:
    dependencies = _project_dependencies("distill")

    assert "transformers>=4.51.1,<4.52.0" in dependencies
