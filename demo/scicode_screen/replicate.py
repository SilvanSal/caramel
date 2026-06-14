"""Replicate selected test-split substeps N times in both conditions to kill n=1 noise.

For each tag: run N vanilla (no background) and N with SciCode background; report k/N correct.
A confirmed knowledge-bound discriminator = reliably wrong vanilla, reliably correct with background.
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

from screen_test import (build_prompt, call_deepseek, fetch_test_rows, load_dotenv, score, strip_fence, ROOT)
from targets import load_targets

N = 5
TAGS = [
    # knowledge-bound candidates (bg present, flipped correct at n=1)
    "Schrodinger_DFT_with_SCF_12.1", "Householder_QR_74.1",
    "Brownian_motion_in_the_optical_tweezer_14.1", "Absorption_coefficient_for_alloy_GaAlAs_21.1",
    "Multiparticle_dynamics_in_the_optical_tweezer_array_32.1",
    "Reflection_spectra_for_a_Distributed_Bragg_Reflector_39.1", "MEELS_conversion_48.1",
    # noise controls (no background, yet flipped -> suspect sampling noise)
    "Davidson_method_16.1", "ising_model_72.1",
    # reasoning-bound controls (stayed wrong even with background)
    "Lanczos_5.1", "SUPG_54.1",
]


def main() -> int:
    import os
    load_dotenv(ROOT / ".env")
    key = os.environ["DEEPSEEK_API_KEY"]
    rows = {r["sub_steps"][0]["step_number"]: r for r in fetch_test_rows()}
    by_tag = {f"{r['problem_name']}_{r['sub_steps'][0]['step_number']}": r for r in fetch_test_rows()}

    summary = []
    for tag in TAGS:
        row = by_tag.get(tag)
        if not row:
            print(f"?? {tag} not found", flush=True); continue
        ss = row["sub_steps"][0]
        deps = row["required_dependencies"]; tcs = ss["test_cases"]
        targets = load_targets(ss["step_number"], len(tcs))
        has_bg = bool(ss.get("step_background", "").strip())
        counts = {}
        for cond in ("vanilla", "background"):
            bg = ss.get("step_background", "") if cond == "background" else None
            ok = 0
            for _ in range(N):
                prompt = build_prompt(deps, ss["step_description_prompt"], ss["function_header"], ss.get("return_line", ""), bg)
                try:
                    resp = call_deepseek(prompt, key)
                    code = strip_fence(resp["choices"][0]["message"]["content"])
                    outcome, _ = score(deps, code, tcs, targets)
                except Exception:
                    outcome = "crash"
                ok += outcome == "correct"
            counts[cond] = ok
        summary.append({"tag": tag, "has_bg": has_bg, "vanilla": counts["vanilla"], "background": counts["background"]})
        print(f"{tag:52} has_bg={has_bg!s:5} vanilla={counts['vanilla']}/{N}  background={counts['background']}/{N}", flush=True)

    (Path(__file__).resolve().parent / "replicate_results.json").write_text(json.dumps(summary, indent=2), encoding="utf-8")
    print("\n=== CONFIRMED knowledge-bound (vanilla<=1, background>=4) ===", flush=True)
    for r in summary:
        if r["vanilla"] <= 1 and r["background"] >= 4:
            print(f"  {r['tag']}  ({r['vanilla']}/{N} -> {r['background']}/{N})", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
