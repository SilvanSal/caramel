"""Compile-run-trace driver for the SAME70 write-trace harness.

    python demo/mcu_errata/harness/run_trace.py --c smoke_main.c --out trace.json
    python demo/mcu_errata/harness/run_trace.py --elf smoke.elf --out trace.json

Compiles a bare-metal C file (arm-none-eabi-gcc, min.ld) if --c is given, generates a
per-run .resc, executes it headless in Renode, and parses the WTRACE lines emitted by the
Python stub peripherals in same70_trace.repl into ordered JSON:

    {"trace": [{"seq": 0, "periph": "mcan0", "offset": 24, "value": 3405643777}, ...]}

Deterministic: same ELF -> same trace (single-core, no timers in the stub platform).
Predicates consume this JSON. Renode and arm-none-eabi-gcc must be on PATH or at the
default Windows install locations.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPL = HERE / "same70_trace.repl"
LD = HERE / "min.ld"

RENODE_DEFAULT = Path("C:/Program Files/Renode/bin/Renode.exe")
GCC_DEFAULT = Path("C:/Program Files (x86)/Arm GNU Toolchain arm-none-eabi/14.2 rel1/bin/arm-none-eabi-gcc.exe")

WTRACE = re.compile(r"WTRACE (\w+) off=0x([0-9A-Fa-f]+) val=0x([0-9A-Fa-f]+)")


def _tool(name: str, default: Path) -> str:
    found = shutil.which(name)
    if found:
        return found
    if default.exists():
        return str(default)
    raise SystemExit(f"ERROR: {name} not found on PATH or at {default}")


def compile_c(c_file: Path, elf_out: Path) -> None:
    gcc = _tool("arm-none-eabi-gcc", GCC_DEFAULT)
    cmd = [gcc, "-mcpu=cortex-m7", "-mthumb", "-nostdlib", "-O1",
           "-T", str(LD), "-o", str(elf_out), str(c_file)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        raise SystemExit(f"COMPILE FAILED:\n{r.stderr}")


def run_renode(elf: Path, duration: str, log_out: Path) -> None:
    renode = _tool("renode", RENODE_DEFAULT)
    resc = log_out.with_suffix(".resc")
    resc.write_text(
        "using sysbus\n"
        'mach create "trace"\n'
        f"machine LoadPlatformDescription @{REPL.as_posix()}\n"
        f"logFile @{log_out.as_posix()}\n"
        "logLevel 1\n"
        f"sysbus LoadELF @{elf.resolve().as_posix()}\n"
        "cpu VectorTableOffset 0x00400000\n"
        f'emulation RunFor "{duration}"\n'
        "quit\n",
        encoding="utf-8",
        newline="\n",
    )
    r = subprocess.run(
        [renode, "--disable-gui", "--console", "-e", f"s @{resc.as_posix()}"],
        capture_output=True, text=True, timeout=300,
    )
    if not log_out.exists():
        raise SystemExit(f"RENODE PRODUCED NO LOG (rc={r.returncode}):\n{r.stdout[-800:]}\n{r.stderr[-800:]}")


def parse_trace(log_file: Path) -> list[dict]:
    trace = []
    for line in log_file.read_text(encoding="utf-8", errors="replace").splitlines():
        m = WTRACE.search(line)
        if m:
            trace.append(
                {"seq": len(trace), "periph": m.group(1),
                 "offset": int(m.group(2), 16), "value": int(m.group(3), 16)}
            )
    return trace


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    src = ap.add_mutually_exclusive_group(required=True)
    src.add_argument("--c", type=Path, help="bare-metal C file to compile and run")
    src.add_argument("--elf", type=Path, help="pre-built ELF to run")
    ap.add_argument("--duration", default="0.005", help="virtual seconds to emulate")
    ap.add_argument("--out", type=Path, required=True, help="trace JSON output path")
    args = ap.parse_args()

    workdir = Path(tempfile.mkdtemp(prefix="mcu_trace_"))
    try:
        elf = args.elf
        if args.c is not None:
            elf = workdir / "subject.elf"
            compile_c(args.c, elf)
        log = workdir / "run.log"
        run_renode(elf, args.duration, log)
        trace = parse_trace(log)
        args.out.write_text(json.dumps({"trace": trace}, indent=2) + "\n",
                            encoding="utf-8", newline="\n")
        print(f"[trace] {len(trace)} writes -> {args.out}")
        return 0
    finally:
        shutil.rmtree(workdir, ignore_errors=True)


if __name__ == "__main__":
    raise SystemExit(main())
