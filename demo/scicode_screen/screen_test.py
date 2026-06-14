"""Screen the HARD SciCode test split (gold withheld) against real h5 targets.

Phase 1 (vanilla, no background): screen each problem's FIRST substep (no prior-step
dependency -> clean attribution) and classify correct / silent_residual / crash vs the
real numeric targets. Phase 2 (--with-background TAGS): re-run given substeps WITH
SciCode's step_background to split knowledge-bound (background fixes it = Caramel target)
from reasoning-bound (stays wrong).
"""
from __future__ import annotations

import json
import multiprocessing as mp
import os
import re
import sys
import urllib.request
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
RUNS = HERE / "runs_test"
RUNS.mkdir(exist_ok=True)
DEEPSEEK_URL = "https://api.deepseek.com/chat/completions"
MODEL = "deepseek-v4-pro"
TIMEOUT = 25


def load_dotenv(path: Path) -> None:
    if not path.is_file():
        return
    for line in path.read_text(encoding="utf-8").splitlines():
        line = line.strip()
        if line and not line.startswith("#") and "=" in line:
            k, v = line.split("=", 1)
            if k.strip() not in os.environ:
                os.environ[k.strip()] = v.strip().strip('"').strip("'")


def fetch_test_rows() -> list:
    cache = HERE / "test.json"
    if cache.is_file():
        return json.loads(cache.read_text(encoding="utf-8"))
    rows = []
    off = 0
    while True:
        url = f"https://datasets-server.huggingface.co/rows?dataset=SciCode1/SciCode&config=default&split=test&offset={off}&length=100"
        req = urllib.request.Request(url, headers={"User-Agent": "x"})
        import urllib.request as u
        with u.urlopen(req, timeout=60) as r:
            data = json.loads(r.read())
        b = data["rows"]
        rows += [x["row"] for x in b]
        if len(b) < 100:
            break
        off += 100
    cache.write_text(json.dumps(rows), encoding="utf-8")
    return rows


def call_deepseek(prompt: str, key: str, timeout: int = 120) -> dict:
    payload = {"model": MODEL, "messages": [{"role": "user", "content": prompt}],
               "stream": False, "max_tokens": 1800, "thinking": {"type": "disabled"}}
    req = urllib.request.Request(DEEPSEEK_URL, data=json.dumps(payload).encode(),
                                 headers={"Authorization": f"Bearer {key}", "Content-Type": "application/json"}, method="POST")
    with urllib.request.urlopen(req, timeout=timeout) as r:
        return json.loads(r.read())


def strip_fence(t: str) -> str:
    t = t.strip()
    m = re.search(r"```(?:python)?\s*(.*?)\s*```", t, re.DOTALL)
    return m.group(1).strip() if m else t


def build_prompt(deps, desc, header, return_line, background=None) -> str:
    bg = f"\nBACKGROUND (scientific knowledge):\n{background}\n" if background else ""
    return (
        "You are completing ONE function from a scientific-computing problem.\n"
        "Use only the dependencies below. Return ONLY a complete Python function definition for the\n"
        "requested function - no markdown fences, no prose, no tests.\n\n"
        f"DEPENDENCIES (already available):\n{deps}\n{bg}\n"
        f"IMPLEMENT THIS FUNCTION:\n{desc}\n\n{header}\n{return_line}\n"
    )


# ---- scoring in a child process against provided targets ----
def _real_cmp(var, target):
    import numpy as np
    if isinstance(target, (list, tuple)):
        return len(var) == len(target) and all(_real_cmp(v, t) for v, t in zip(var, target))
    try:
        return bool(np.allclose(np.asarray(var, dtype=complex), np.asarray(target, dtype=complex), rtol=1e-4, atol=1e-6))
    except Exception:
        return var == target


def _compat_shim():
    # scipy 1.16 removed deprecated aliases that SciCode deps still import.
    try:
        import scipy.integrate as si
        for old, new in (("simps", "simpson"), ("trapz", "trapezoid"), ("cumtrapz", "cumulative_trapezoid")):
            if not hasattr(si, old) and hasattr(si, new):
                setattr(si, old, getattr(si, new))
    except Exception:
        pass


def _worker(q, deps, cand_code, test_cases, targets):
    _compat_shim()
    try:
        ns0 = {}
        exec(deps, ns0)
        exec(cand_code, ns0)
    except Exception as exc:  # noqa: BLE001
        q.put(("crash", f"exec: {type(exc).__name__}: {str(exc)[:80]}")); return
    n_ok = n_wrong = n_err = n_skip = 0
    for tc, (st, tgt) in zip(test_cases, targets):
        if st != "OK":
            n_skip += 1; continue
        try:
            ns = {}
            exec(deps, ns); exec(cand_code, ns)
            ns["cmp_tuple_or_list"] = _real_cmp
            ns["target"] = tgt
            exec(tc, ns)
            n_ok += 1
        except AssertionError:
            n_wrong += 1
        except Exception:
            n_err += 1
    if n_ok + n_wrong + n_err == 0:
        q.put(("skip", "no usable targets"))
    elif n_wrong == 0 and n_err == 0:
        q.put(("correct", f"{n_ok} cases"))
    elif n_wrong > 0:
        q.put(("silent_residual", f"ok={n_ok} wrong={n_wrong} err={n_err}"))
    else:
        q.put(("crash", f"runtime err ok={n_ok} err={n_err}"))


def score(deps, cand_code, test_cases, targets):
    ctx = mp.get_context("spawn")
    q = ctx.Queue()
    p = ctx.Process(target=_worker, args=(q, deps, cand_code, test_cases, targets))
    p.start(); p.join(TIMEOUT)
    if p.is_alive():
        p.terminate(); p.join(); return "timeout", f">{TIMEOUT}s"
    try:
        return q.get_nowait()
    except Exception:
        return "crash", "no result"


def main() -> int:
    from targets import load_targets
    load_dotenv(ROOT / ".env")
    key = os.environ.get("DEEPSEEK_API_KEY")
    if not key:
        print("DEEPSEEK_API_KEY missing", file=sys.stderr); return 2

    with_bg = "--with-background" in sys.argv
    only = None
    if with_bg:
        i = sys.argv.index("--with-background")
        only = set(sys.argv[i + 1].split(",")) if i + 1 < len(sys.argv) else set()

    rows = fetch_test_rows()
    results = []
    for row in rows:
        ss = row["sub_steps"][0]  # first substep: no prior-step dependency
        key_id = ss["step_number"]
        tag = f"{row['problem_name']}_{key_id}"
        if only is not None and tag not in only:
            continue
        deps = row["required_dependencies"]
        tcs = ss["test_cases"]
        targets = load_targets(key_id, len(tcs))
        if targets is None:
            print(f"--  {tag:38} no h5 key", flush=True); continue
        bg = ss.get("step_background", "") if with_bg else None
        prompt = build_prompt(deps, ss["step_description_prompt"], ss["function_header"], ss.get("return_line", ""), bg)
        try:
            resp = call_deepseek(prompt, key)
            code = strip_fence(resp["choices"][0]["message"]["content"])
        except Exception as exc:  # noqa: BLE001
            print(f"!!  {tag:38} api_error {str(exc)[:60]}", flush=True); continue
        suffix = "_bg" if with_bg else ""
        (RUNS / f"{tag}{suffix}.py").write_text(code + "\n", encoding="utf-8")
        outcome, detail = score(deps, code, tcs, targets)
        results.append({"tag": tag, "step": key_id, "problem_id": row["problem_id"],
                        "outcome": outcome, "detail": detail, "with_background": with_bg,
                        "has_background": bool(ss.get("step_background", "").strip()),
                        "background": ss.get("step_background", "")[:600],
                        "desc": ss["step_description_prompt"][:240], "response_id": resp.get("id")})
        mark = {"correct": "ok ", "silent_residual": ">> ", "crash": "xx ", "timeout": "TO ", "skip": "-- "}.get(outcome, "?? ")
        print(f"{mark}{tag:38} {('BG ' if with_bg else '')}{outcome:16} {detail}", flush=True)

    out = HERE / ("screen_test_bg.json" if with_bg else "screen_test.json")
    out.write_text(json.dumps(results, indent=2), encoding="utf-8")
    sr = [r for r in results if r["outcome"] == "silent_residual"]
    print(f"\n=== {len(sr)} silent residuals / {len(results)} screened ===", flush=True)
    for r in sr:
        print(f"  {r['tag']:38} has_bg={r['has_background']}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
