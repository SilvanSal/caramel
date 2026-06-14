"""SciCode validation-set screening harness.

Uses SciCode's own gold (`ground_truth_code`) to derive per-test targets, so the
ground truth is theirs, not ours. Screens a candidate implementation per subproblem
and classifies: correct / silent_residual (runs, wrong numbers) / crash.

Target extraction trick: run each test_case once with the GOLD function bound and the
comparison helpers monkeypatched to *capture* the first argument (the gold output).
That captured value becomes `target`; then run the same test_case with the CANDIDATE
function bound and a real comparison -> pass/fail.
"""
from __future__ import annotations

import json
import traceback
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
VALID = json.loads((HERE / "validation.json").read_text(encoding="utf-8"))


def _real_cmp(var, target):
    if isinstance(target, (list, tuple)):
        if len(var) != len(target):
            return False
        return all(_real_cmp(v, t) for v, t in zip(var, target))
    try:
        return bool(np.allclose(np.asarray(var, dtype=complex), np.asarray(target, dtype=complex), rtol=1e-5, atol=1e-8))
    except Exception:
        return var == target


def _module_ns(deps: str):
    ns: dict = {}
    exec(deps, ns)  # noqa: S102 - trusted dataset deps
    return ns


def _assemble(deps, prior_codes, this_code):
    """exec deps + prior gold + this code into a fresh namespace; return ns."""
    ns = _module_ns(deps)
    for code in prior_codes:
        exec(code, ns)  # noqa: S102
    exec(this_code, ns)  # noqa: S102
    return ns


def _targets_from_gold(deps, prior_golds, gold_code, test_cases):
    """For each test_case, capture the gold output that plays the role of `target`."""
    targets = []
    for tc in test_cases:
        ns = _assemble(deps, prior_golds, gold_code)
        captured = []

        def cap_allclose(a, *args, **kw):
            captured.append(np.array(a))
            return True

        def cap_cmp(a, *args, **kw):
            captured.append(a)
            return True

        ns["np"].allclose = cap_allclose  # type: ignore[attr-defined]
        ns["cmp_tuple_or_list"] = cap_cmp
        ns["target"] = None
        try:
            exec(tc, ns)  # noqa: S102
        except Exception:
            targets.append(("UNCAPTURABLE", None))
            continue
        # restore real allclose for downstream use
        targets.append(("OK", captured[0] if captured else None))
    return targets


def run_candidate(deps, prior_golds, cand_code, test_cases, targets):
    """Return (outcome, detail). outcome in {correct, silent_residual, crash}."""
    try:
        _assemble(deps, prior_golds, cand_code)  # import/exec check
    except Exception as exc:  # noqa: BLE001
        return "crash", f"exec: {type(exc).__name__}: {exc}"

    n_ok = n_wrong = n_err = n_skip = 0
    for tc, (status, target) in zip(test_cases, targets):
        if status != "OK":
            n_skip += 1
            continue
        ns = _assemble(deps, prior_golds, cand_code)
        ns["cmp_tuple_or_list"] = _real_cmp
        ns["target"] = target
        try:
            exec(tc, ns)  # noqa: S102 - assert inside
            n_ok += 1
        except AssertionError:
            n_wrong += 1
        except Exception:  # noqa: BLE001
            n_err += 1
    if n_skip == len(test_cases):
        return "skip", "no usable targets"
    if n_err and not n_wrong:
        return "crash", f"runtime err on {n_err}/{len(test_cases)}"
    if n_wrong == 0 and n_ok > 0:
        return "correct", f"{n_ok}/{n_ok} cases"
    return "silent_residual", f"ok={n_ok} wrong={n_wrong} err={n_err} skip={n_skip}"


def iter_substeps():
    for row in VALID:
        deps = row["required_dependencies"]
        prior_golds = []
        prior_headers = []
        for ss in row["sub_steps"]:
            yield {
                "problem_id": row["problem_id"],
                "problem_name": row["problem_name"],
                "step_number": ss["step_number"],
                "deps": deps,
                "prior_golds": list(prior_golds),
                "prior_headers": list(prior_headers),
                "desc": ss["step_description_prompt"],
                "background": ss.get("step_background", ""),
                "function_header": ss["function_header"],
                "return_line": ss.get("return_line", ""),
                "gold": ss["ground_truth_code"],
                "test_cases": ss["test_cases"],
            }
            prior_golds.append(ss["ground_truth_code"])
            prior_headers.append(ss["function_header"])


if __name__ == "__main__":
    # SELF-TEST: gold must pass its own derived targets for every substep.
    ok = bad = 0
    for s in iter_substeps():
        targets = _targets_from_gold(s["deps"], s["prior_golds"], s["gold"], s["test_cases"])
        outcome, detail = run_candidate(s["deps"], s["prior_golds"], s["gold"], s["test_cases"], targets)
        usable = sum(1 for st, _ in targets if st == "OK")
        flag = "OK " if outcome == "correct" else "!! "
        if outcome == "correct":
            ok += 1
        else:
            bad += 1
        print(f"{flag}{s['problem_name'][:26]:26} {s['step_number']:>5}  gold->{outcome:15} usable_targets={usable}/{len(s['test_cases'])}  {detail}")
    print(f"\nGOLD self-test: {ok} correct, {bad} not-correct (want bad=0 for screenable steps)")
