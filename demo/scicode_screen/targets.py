"""Load SciCode numeric targets from test_data.h5 (replicates process_hdf5_to_tuple)."""
from __future__ import annotations

from pathlib import Path

import h5py
import numpy as np

H5 = Path(__file__).resolve().parent / "eval_data" / "test_data.h5"


def _coerce(v):
    if isinstance(v, bytes):
        return v.decode("utf-8")
    if isinstance(v, np.ndarray) and v.ndim == 0:
        return v.item()
    return v


def _read_group(group):
    vals = []
    for key in sorted(group.keys(), key=lambda s: (len(s), s)):
        item = group[key]
        if isinstance(item, h5py.Group):
            vals.append(_read_group(item))
        else:
            vals.append(_coerce(item[()]))
    return vals[0] if len(vals) == 1 else tuple(vals)


def load_targets(step_id: str, num_test: int):
    """Return a list of `num_test` targets for a step id like '13.1'."""
    out = []
    with h5py.File(H5, "r") as f:
        if step_id not in f:
            return None
        grp = f[step_id]
        for i in range(num_test):
            tname = f"test{i + 1}"
            if tname not in grp:
                out.append(("MISSING", None))
                continue
            out.append(("OK", _read_group(grp[tname])))
    return out


if __name__ == "__main__":
    # Validate h5 targets against gold-captured targets on the validation split.
    import json
    from harness2 import _assemble  # noqa
    valid = json.loads((Path(__file__).resolve().parent / "validation.json").read_text())
    import numpy as np

    def capture_from_gold(deps, prior, gold, tcs):
        res = []
        for tc in tcs:
            ns = _assemble(deps, prior, gold)
            cap = []
            ns["np"].allclose = lambda a, *x, **k: (cap.append(np.array(a)), True)[1]
            ns["cmp_tuple_or_list"] = lambda a, *x, **k: (cap.append(a), True)[1]
            ns["target"] = None
            try:
                exec(tc, ns); res.append(cap[0] if cap else None)
            except Exception:
                res.append(None)
        return res

    checked = match = 0
    for row in valid:
        deps = row["required_dependencies"]; prior = []
        for ss in row["sub_steps"]:
            key = ss["step_number"]
            tcs = ss["test_cases"]
            gold_t = capture_from_gold(deps, prior, ss["ground_truth_code"], tcs)
            h5_t = load_targets(key, len(tcs))
            prior.append(ss["ground_truth_code"])
            if h5_t is None:
                continue
            for gt, (st, ht) in zip(gold_t, h5_t):
                if gt is None or st != "OK":
                    continue
                checked += 1
                try:
                    ok = np.allclose(np.asarray(gt, dtype=complex).ravel(),
                                     np.asarray(ht, dtype=complex).ravel(), rtol=1e-4, atol=1e-6)
                except Exception:
                    ok = (gt == ht)
                match += bool(ok)
    print(f"h5-vs-gold target check: {match}/{checked} match")
