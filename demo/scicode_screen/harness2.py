"""Timeout-guarded SciCode validation screening harness.

Each subproblem is evaluated in a child process with a wall-clock timeout, so a heavy
or looping gold/candidate step is killed instead of stalling the run. Ground truth =
SciCode's own gold (targets captured from it). Classifies a candidate per subproblem as
correct / silent_residual / crash / timeout / skip.
"""
from __future__ import annotations

import json
import multiprocessing as mp
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
VALID = json.loads((HERE / "validation.json").read_text(encoding="utf-8"))
TIMEOUT = 25  # seconds per subproblem


def _real_cmp(var, target):
    import numpy as np
    if isinstance(target, (list, tuple)):
        return len(var) == len(target) and all(_real_cmp(v, t) for v, t in zip(var, target))
    try:
        return bool(np.allclose(np.asarray(var, dtype=complex), np.asarray(target, dtype=complex), rtol=1e-5, atol=1e-8))
    except Exception:
        return var == target


def _assemble(deps, prior_codes, this_code):
    ns: dict = {}
    exec(deps, ns)
    for code in prior_codes:
        exec(code, ns)
    exec(this_code, ns)
    return ns


def _worker(q, deps, prior_golds, gold_code, cand_code, test_cases):
    import numpy as np
    try:
        _assemble(deps, prior_golds, cand_code)
    except Exception as exc:  # noqa: BLE001
        q.put(("crash", f"exec: {type(exc).__name__}: {exc}"))
        return

    n_ok = n_wrong = n_err = n_skip = 0
    for tc in test_cases:
        # 1) capture gold target
        try:
            gns = _assemble(deps, prior_golds, gold_code)
            captured = []
            gns["np"].allclose = lambda a, *x, **k: (captured.append(np.array(a)), True)[1]
            gns["cmp_tuple_or_list"] = lambda a, *x, **k: (captured.append(a), True)[1]
            gns["target"] = None
            exec(tc, gns)
            if not captured:
                n_skip += 1
                continue
            target = captured[0]
        except Exception:
            n_skip += 1
            continue
        # 2) run candidate against that target
        try:
            cns = _assemble(deps, prior_golds, cand_code)
            cns["cmp_tuple_or_list"] = _real_cmp
            cns["target"] = target
            exec(tc, cns)
            n_ok += 1
        except AssertionError:
            n_wrong += 1
        except Exception:
            n_err += 1

    if n_skip == len(test_cases):
        q.put(("skip", "no usable targets"))
    elif n_wrong == 0 and n_ok > 0 and n_err == 0:
        q.put(("correct", f"{n_ok} cases"))
    elif n_wrong > 0:
        q.put(("silent_residual", f"ok={n_ok} wrong={n_wrong} err={n_err} skip={n_skip}"))
    else:
        q.put(("crash", f"runtime err ok={n_ok} err={n_err} skip={n_skip}"))


def evaluate(deps, prior_golds, gold_code, cand_code, test_cases, timeout=TIMEOUT):
    ctx = mp.get_context("spawn")
    q = ctx.Queue()
    p = ctx.Process(target=_worker, args=(q, deps, prior_golds, gold_code, cand_code, test_cases))
    p.start()
    p.join(timeout)
    if p.is_alive():
        p.terminate()
        p.join()
        return "timeout", f">{timeout}s"
    try:
        return q.get_nowait()
    except Exception:  # noqa: BLE001
        return "crash", "no result from worker"


def iter_substeps():
    for row in VALID:
        deps = row["required_dependencies"]
        prior_golds, prior_headers = [], []
        for ss in row["sub_steps"]:
            yield {
                "problem_id": row["problem_id"], "problem_name": row["problem_name"],
                "step_number": ss["step_number"], "deps": deps,
                "prior_golds": list(prior_golds), "prior_headers": list(prior_headers),
                "desc": ss["step_description_prompt"], "background": ss.get("step_background", ""),
                "function_header": ss["function_header"], "return_line": ss.get("return_line", ""),
                "gold": ss["ground_truth_code"], "test_cases": ss["test_cases"],
            }
            prior_golds.append(ss["ground_truth_code"])
            prior_headers.append(ss["function_header"])


if __name__ == "__main__":
    only = sys.argv[1] if len(sys.argv) > 1 else None  # optional problem_name filter
    ok = bad = 0
    for s in iter_substeps():
        if only and only.lower() not in s["problem_name"].lower():
            continue
        outcome, detail = evaluate(s["deps"], s["prior_golds"], s["gold"], s["gold"], s["test_cases"])
        good = outcome == "correct"
        ok += good
        bad += not good
        print(f"{'OK ' if good else '!! '}{s['problem_name'][:24]:24} {s['step_number']:>5}  gold->{outcome:15} {detail}", flush=True)
    print(f"\nGOLD self-test: {ok} correct / {ok + bad} total (non-correct are heavy/uncapturable, excluded from screen)", flush=True)
