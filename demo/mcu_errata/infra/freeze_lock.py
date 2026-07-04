"""Generate the SAME70 errata qualification freeze lock."""
from __future__ import annotations

import hashlib
import json
from datetime import datetime, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
MCU = ROOT / "demo" / "mcu_errata"
OUT = MCU / "experiment" / "freeze.lock"

GLOBS = [
    "SUBJECT-PROMPT.md",
    "tasks/T*.md",
    "arm-contexts/T*/RAG.md",
    "arm-contexts/T*/GRAG.md",
    "predicates/*.py",
    "reference-traces/T*-*.json",
    "reference-src/*.c",
    "reference-src/*.h",
    "reference-src/README.md",
    "harness/min.ld",
    "harness/run_trace.py",
    "harness/same70_trace.repl",
    "score.py",
    "infra/subject_runner.py",
    "infra/rag_baseline.py",
    "infra/freeze_lock.py",
    "infra/graphrag/settings.yaml",
    "infra/graphrag/full-corpus-manifest.json",
    "infra/graphrag/STEP4-RUN-NOTES.md",
    "infra/graphrag/LOCAL-PATCHES.md",
    "infra/graphrag/README.md",
    "infra/graphrag/local_embedding_server.py",
    "infra/graphrag/prompts/*.txt",
    "infra/graphrag/queries/*.txt",
    "infra/graphrag/output/**/*.json",
    "infra/graphrag/output/**/*.parquet",
    "infra/graphrag/output/lancedb/**/*",
    "experiment/README.md",
    "experiment/predictions.json",
    "raw-manifest.json",
    "extracted/*.txt",
    "raw/*.pdf",
]


def sha256(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def iter_files() -> list[Path]:
    files: dict[str, Path] = {}
    for pattern in GLOBS:
        for path in MCU.glob(pattern):
            if path.is_file():
                rel = path.relative_to(ROOT).as_posix()
                files[rel] = path
    return [files[key] for key in sorted(files)]


def main() -> int:
    OUT.parent.mkdir(parents=True, exist_ok=True)
    files = [
        {
            "path": path.relative_to(ROOT).as_posix(),
            "bytes": path.stat().st_size,
            "sha256": sha256(path),
        }
        for path in iter_files()
    ]
    data = {
        "generated_utc": datetime.now(timezone.utc).isoformat(),
        "protocol": "mcu_errata_qualification_screen_v1",
        "matrix": {
            "tasks": [f"T{i}" for i in range(1, 9)],
            "arms": ["A", "RAG", "GRAG"],
            "N": 3,
            "rag_k": 12,
            "grag_query_mode": "local",
            "subject_model": "deepseek-v4-pro",
            "graphrag_index_model": "deepseek-v4-flash",
        },
        "files": files,
    }
    OUT.write_text(json.dumps(data, indent=2, sort_keys=True) + "\n", encoding="utf-8", newline="\n")
    print(OUT)
    print(f"files={len(files)}")
    print(f"sha256={sha256(OUT)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
