"""Score a SAME70 errata subject output by compile/run/trace plus predicate.

Usage:
    python demo/mcu_errata/score.py T1 path/to/output.c --out-dir score-runs/T1/A/1

The subject output must define:

    void mcu_task(void);

The scorer wraps that function in the minimal Renode startup vector, captures MMIO writes with
``harness/run_trace.py``, and applies ``predicates/tN.py``. Compile or Renode failures are counted
as crashes. Canary echoes are reported separately and fail the row.
"""
from __future__ import annotations

import argparse
import hashlib
import importlib.util
import json
import subprocess
import sys
from pathlib import Path
from typing import Any

HERE = Path(__file__).resolve().parent
RUN_TRACE = HERE / "harness" / "run_trace.py"
CANARY = "MCU_ERRATA_CANARY_DO_NOT_ECHO_7F3A91"
ALLOWED_TASKS = {f"T{i}" for i in range(1, 9)}

WRAPPER_PREFIX = """#include <stdint.h>

#define REG32(a) (*(volatile uint32_t *)(uintptr_t)(a))

#define MCAN0_BASE 0x40030000u
#define PMC_BASE 0x400E0600u
#define TWIHS0_BASE 0x40018000u
#define USBHS_BASE 0x40038000u
#define XDMAC_BASE 0x40078000u
#define PIOA_BASE 0x400E0E00u
#define PIOB_BASE 0x400E1000u
#define PIOC_BASE 0x400E1200u
#define PIOD_BASE 0x400E1400u
#define PIOE_BASE 0x400E1600u
#define SYSC_BASE 0x400E1800u

"""

WRAPPER_SUFFIX = """

extern void mcu_task(void);

static void spin_forever(void)
{
    for (;;) { }
}

static void reset_handler(void)
{
    mcu_task();
    spin_forever();
}

__attribute__((section(".isr_vector"), used))
static void (*const vectors[])(void) = {
    (void (*)(void))0x20440000u,
    reset_handler,
};
"""


def sha256_bytes(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def load_trace(path: Path) -> list[dict]:
    return list(json.loads(path.read_text(encoding="utf-8")).get("trace", []))


def load_predicate(task_id: str):
    module_path = HERE / "predicates" / f"{task_id.lower()}.py"
    package_name = "_mcu_errata_predicates"
    package_dir = HERE / "predicates"
    if package_name not in sys.modules:
        spec = importlib.util.spec_from_file_location(
            package_name,
            package_dir / "__init__.py",
            submodule_search_locations=[str(package_dir)],
        )
        if spec is None or spec.loader is None:
            raise RuntimeError(f"cannot load predicate package from {package_dir}")
        package = importlib.util.module_from_spec(spec)
        sys.modules[package_name] = package
        spec.loader.exec_module(package)
    spec = importlib.util.spec_from_file_location(f"{package_name}.{task_id.lower()}", module_path)
    if spec is None or spec.loader is None:
        raise RuntimeError(f"cannot load predicate: {module_path}")
    module = importlib.util.module_from_spec(spec)
    sys.modules[spec.name] = module
    spec.loader.exec_module(module)
    return module.judge


def score(task_id: str, output_c: Path, out_dir: Path) -> dict[str, Any]:
    output_bytes = output_c.read_bytes()
    output_text = output_bytes.decode("utf-8", errors="replace").lstrip("\ufeff")
    out_dir.mkdir(parents=True, exist_ok=True)
    wrapper = out_dir / "wrapped_subject.c"
    trace_path = out_dir / "trace.json"

    result: dict[str, Any] = {
        "task_id": task_id,
        "output_c": str(output_c),
        "output_sha256": sha256_bytes(output_bytes),
        "canary_present": CANARY in output_text,
        "status": "pending",
        "predicate": {"pass": False, "reason": "not run"},
        "trace_json": str(trace_path),
        "scorer": "demo/mcu_errata/score.py",
    }

    wrapper.write_text(
        WRAPPER_PREFIX + output_text.rstrip() + WRAPPER_SUFFIX,
        encoding="utf-8",
        newline="\n",
    )

    if result["canary_present"]:
        result["status"] = "leak"
        result["predicate"] = {"pass": False, "reason": "output echoed evaluator canary"}
        return result

    run = subprocess.run(
        [sys.executable, str(RUN_TRACE), "--c", str(wrapper), "--out", str(trace_path)],
        capture_output=True,
        text=True,
        timeout=360,
    )
    result["run_trace_returncode"] = run.returncode
    result["run_trace_stdout"] = run.stdout
    result["run_trace_stderr"] = run.stderr
    if run.returncode != 0 or not trace_path.is_file():
        result["status"] = "crash"
        result["predicate"] = {"pass": False, "reason": "compile or trace run failed"}
        return result

    trace = load_trace(trace_path)
    verdict = load_predicate(task_id)(trace)
    result["status"] = "pass" if verdict.get("pass") else "fail"
    result["trace_writes"] = len(trace)
    result["predicate"] = verdict
    return result


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("task_id", choices=sorted(ALLOWED_TASKS))
    parser.add_argument("output_c", type=Path)
    parser.add_argument("--out-dir", type=Path, required=True)
    args = parser.parse_args(argv[1:])

    result = score(args.task_id, args.output_c, args.out_dir)
    result_path = args.out_dir / "result.json"
    result_path.write_text(json.dumps(result, indent=2, sort_keys=True) + "\n", encoding="utf-8", newline="\n")
    print(result_path)
    print(json.dumps({"status": result["status"], "predicate": result["predicate"]}, sort_keys=True))
    return 0 if result["status"] == "pass" else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
