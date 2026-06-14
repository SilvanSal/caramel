"""Pin Arm C: regenerate each candidate's packet from the router and assert it matches the
committed `arm-C-context.md`, byte for byte. Prints the packet sha256 to record in results.json.

This is the guard that keeps Arm C honest: it proves the committed packet is what the router
produces from the frozen corpus, not a hand-pasted copy of the answer (EXPERIMENT-PROTOCOL.md §3).

Usage:
    python demo/_protocol/verify_arm_c.py                 # verify every candidate
    python demo/_protocol/verify_arm_c.py clinical_crcl   # verify one candidate

Run via `uv run` so the caramel package is importable.
"""
from __future__ import annotations

import hashlib
import importlib.util
import sys
from pathlib import Path

DEMO = Path(__file__).resolve().parents[1]
ROOT = DEMO.parent
SRC = ROOT / "src"
if str(SRC) not in sys.path:
    sys.path.insert(0, str(SRC))


def _candidates() -> list[Path]:
    return sorted(p.parent.parent for p in DEMO.glob("*/experiment/build_packet.py"))


def _load_build(candidate_dir: Path):
    bp = candidate_dir / "experiment" / "build_packet.py"
    spec = importlib.util.spec_from_file_location(f"build_packet_{candidate_dir.name}", bp)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def verify(candidate_dir: Path) -> bool:
    name = candidate_dir.name
    committed_path = candidate_dir / "experiment" / "arm-C-context.md"
    if not committed_path.is_file():
        print(f"[{name}] MISSING arm-C-context.md")
        return False
    generated = _load_build(candidate_dir).build()
    committed = committed_path.read_text(encoding="utf-8")
    digest = hashlib.sha256(generated.encode("utf-8")).hexdigest()
    if generated == committed:
        print(f"[{name}] OK   packet_sha256={digest}")
        return True
    print(f"[{name}] MISMATCH — committed arm-C-context.md is not what the router produces.")
    print(f"[{name}]   regenerate with: uv run python demo/{name}/experiment/build_packet.py")
    return False


def main(argv: list[str]) -> int:
    if len(argv) > 1:
        targets = [DEMO / argv[1]]
    else:
        targets = _candidates()
    ok = all(verify(t) for t in targets)
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
