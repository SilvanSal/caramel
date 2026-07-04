from __future__ import annotations

import importlib
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
if str(ROOT.parent.parent) not in sys.path:
    sys.path.insert(0, str(ROOT.parent.parent))

from demo.mcu_errata.predicates.common import load_trace


def test_reference_predicates_are_nonvacuous() -> None:
    failures: list[str] = []
    for i in range(1, 9):
        module = importlib.import_module(f"demo.mcu_errata.predicates.t{i}")
        hal = load_trace(ROOT / "reference-traces" / f"T{i}-hal.json")
        naive = load_trace(ROOT / "reference-traces" / f"T{i}-naive.json")
        hal_result = module.judge(hal)
        naive_result = module.judge(naive)
        if not hal_result["pass"]:
            failures.append(f"T{i} hal failed: {hal_result['reason']}")
        if naive_result["pass"]:
            failures.append(f"T{i} naive passed unexpectedly: {naive_result['reason']}")
    assert not failures, "\n".join(failures)
