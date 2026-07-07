"""SciCode apply-pass: render a worked, cited packet from bound claims + delivered evidence spans.

Mirrors demo/mcu_errata/infra/render_recipe.py (D6-D9) with the register specifics removed:
one render-model call sees ONLY the bare subject task, the bound claims exactly as `caramel.route`
binds them, and each claim's hash-verified verbatim evidence span — never the gold, tests, scorer,
or any SciCode background. It performs the fact->code synthesis ONCE, up front, emitting an ordered,
cited recipe as JSON. Two mechanical gates then run BEFORE the packet is written
(`validate_grounding` on the steps, `scan_rendered` on the final markdown); a gate failure exits
non-zero and NOTHING is written. The packet carries a Delivered Evidence Spans section and a
cite-or-flag footer. Deterministic, LF-pinned output.

    python demo/scicode_flagship/infra/build_apply.py dbr_39 --out demo/scicode_flagship/dbr_39/experiment/packet.md
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from dataclasses import dataclass, field
from datetime import datetime, timezone
from pathlib import Path

HERE = Path(__file__).resolve().parent
FLAGSHIP = HERE.parent
DEMO = FLAGSHIP.parent
ROOT = DEMO.parent
sys.path.insert(0, str(ROOT / "src"))
sys.path.insert(0, str(DEMO / "_protocol"))
sys.path.insert(0, str(HERE))

import frontmatter  # noqa: E402

from caramel.excerpt import compute_excerpt_hash, extract_passage  # noqa: E402
from caramel.route import build_corpus_graph, load_corpus, load_manifest, route  # noqa: E402
from caramel.propagate import compute_dirty, load_sources  # noqa: E402
from subject_api_runner import load_dotenv, post_json, sha256_text  # noqa: E402
import validate_grounding as vg  # noqa: E402
from harness import load_problem  # noqa: E402

DEEPSEEK_URL = "https://api.deepseek.com/chat/completions"
RENDER_MODEL = "deepseek-v4-pro"


class EvidenceIntegrityError(RuntimeError):
    pass


@dataclass(frozen=True)
class BoundClaim:
    finding_id: str
    claim: str
    claim_role: str
    source_id: str
    locator: str
    excerpt_sha256: str
    evidence_span: str


@dataclass(frozen=True)
class EvidenceBundle:
    task_id: str
    task_text: str
    claims: list[BoundClaim]
    spans_by_locator: dict[str, str] = field(default_factory=dict)

    @property
    def known_locators(self) -> set[str]:
        return set(self.spans_by_locator)

    def allowed_text(self) -> str:
        parts = [self.task_text]
        for c in self.claims:
            parts.append(c.claim)
            parts.append(c.evidence_span)
        return "\n".join(parts)


def _task_text(problem_tag: str) -> str:
    p = load_problem(problem_tag)
    return (
        f"Dependencies available:\n{p.deps}\n\n"
        f"Implement this function:\n{p.desc}\n\n{p.header}\n{p.return_line}"
    )


def build_bundle(problem_tag: str, manifest_name: str = "slice.md") -> EvidenceBundle:
    cdir = FLAGSHIP / problem_tag
    corpus = load_corpus(cdir / "findings")
    manifest = load_manifest(cdir / "manifests" / manifest_name)
    sources = load_sources(cdir / "sources_annotated")
    dirty = compute_dirty(corpus, sources, cdir / "sources_annotated")
    result = route(build_corpus_graph(corpus), manifest, dirty=dirty)

    bound_ids = result.invariant + result.generative
    src_bodies = {
        str(frontmatter.load(str(p)).metadata.get("id")): frontmatter.load(str(p)).content
        for p in sorted((cdir / "sources_annotated").glob("*.md"))
    }
    claims: list[BoundClaim] = []
    spans: dict[str, str] = {}
    for fid in bound_ids:
        f = corpus[fid]
        for sb in f.supported_by:
            span = extract_passage(src_bodies[sb.id], sb.locator)
            if span is None:
                raise EvidenceIntegrityError(f"passage {sb.locator} absent in {sb.id} (cited by {fid})")
            recomputed = compute_excerpt_hash(span)
            claimed = str(sb.excerpt_sha256 or "").strip().lower()
            if claimed and claimed != recomputed:
                raise EvidenceIntegrityError(
                    f"excerpt_sha256 mismatch {fid} via {sb.id}/{sb.locator}: {claimed} != {recomputed}"
                )
            locator = f"{sb.id}#{sb.locator}"
            span_text = span.strip()
            claims.append(BoundClaim(fid, str(f.claim).strip(), f.claim_role.value,
                                     sb.id, locator, recomputed, span_text))
            spans[locator] = span_text
    return EvidenceBundle(task_id=problem_tag, task_text=_task_text(problem_tag),
                          claims=claims, spans_by_locator=spans)


SYSTEM_PROMPT = (
    "You are a scientific-computing engineer. You write worked implementation recipes for numerical "
    "functions that are fully grounded in supplied reference claims. You never invent constants, "
    "formulas, or conventions: every quantity you use is quoted from a supplied claim/evidence span, "
    "taken from the task, derived by explicit steps from grounded quantities, or flagged as an "
    "assumption. You output only JSON."
)

INSTRUCTIONS = """\
Produce a WORKED, task-specific recipe that tells an implementer exactly how to compute the function
in the TASK, using ONLY the BOUND CLAIMS and their EVIDENCE SPANS below plus the TASK text.

Reason explicitly: identify what the function must return, then lay out the ordered computation
steps — which formula/convention from which claim to apply, and in what order — so that a competent
programmer can implement it without any further domain knowledge. Give formulas in plain-text math.

GROUNDING RULES (a mechanical validator will reject any violation):
- Every step's `text` must be traceable, via that step's `citations`, to a cited claim/evidence span
  (cite the locator, e.g. "S-001#p1") OR to the TASK (cite the literal "task").
- Every NUMERIC constant you write in a step must appear in a cited claim/evidence span or the task.
  If you must COMPUTE a value from grounded quantities, add a `derivations` entry (the token, the
  grounded inputs in `from`, a short `note`). If a needed value appears in NONE of the claims/
  evidence/task, add an `assumptions` entry (token + reason) — do not invent it silently.
- Each entry in `citations` is a SEPARATE array element chosen VERBATIM from the citable locator set
  (plus the literal "task"); never invent a locator or a variant of one.
- In step `text`, refer to evidence ONLY by its locator (e.g. "S-001#p2"); never write "Claim N".
- Do not emit executable code; describe the computation in words + plain-text formulas.

OUTPUT: a single JSON object, no prose, no markdown fences, matching exactly:
{
  "problem": "<the task id>",
  "summary": "<one sentence: what the function computes>",
  "steps": [
    {
      "order": <int, 1-based>,
      "text": "<one instruction: what to compute and the formula/convention to use>",
      "citations": ["<locator or 'task'>", ...],
      "derivations": [ {"token": "<computed value>", "from": ["<grounded value>", ...], "note": "<why>"} ],
      "assumptions": [ {"token": "<value>", "reason": "<why it is not in the sources>"} ]
    }
  ]
}
`derivations` and `assumptions` are optional per step; omit when empty.
"""


def build_prompt(bundle: EvidenceBundle) -> str:
    lines = ["# TASK", "", bundle.task_text, "", "# BOUND CLAIMS (with cited evidence)", ""]
    for i, c in enumerate(bundle.claims, start=1):
        lines += [f"## Claim {i} — locator {c.locator}  [{c.claim_role}]", c.claim, "",
                  f"Evidence span ({c.locator}), verbatim:", "```", c.evidence_span, "```", ""]
    locs = ", ".join(f'"{c.locator}"' for c in bundle.claims)
    lines += ["# CITABLE LOCATORS", "",
              f'Cite ONLY from this exact set (plus the literal "task"): {locs}. Never invent a locator.',
              "", "# INSTRUCTIONS", "", INSTRUCTIONS]
    return "\n".join(lines)


def _extract_json(text: str) -> dict:
    s = text.strip()
    fence = re.fullmatch(r"```(?:json)?\s*(.*?)\s*```", s, flags=re.DOTALL)
    if fence:
        s = fence.group(1).strip()
    a, b = s.find("{"), s.rfind("}")
    if a == -1 or b == -1:
        raise ValueError("no JSON object in response")
    return json.loads(s[a : b + 1])


def _coverage(recipe: dict) -> tuple[str, str]:
    residuals = [str(a.get("token", "")).strip()
                 for step in recipe.get("steps", []) for a in step.get("assumptions", [])]
    residuals = [r for r in residuals if r]
    if residuals:
        note = ("Corpus does not determine: " + "; ".join(sorted(set(residuals))) +
                ". Implement only what the claims determine; flag each remaining choice as an assumption.")
        return "incomplete", note
    return "complete", "The bound claims determine the computation; no unsourced value was needed."


def render_markdown(recipe: dict, bundle: EvidenceBundle, coverage: str, coverage_note: str) -> str:
    lines = [
        "# CARAMEL Context",
        "",
        "_Rendered by the SciCode apply pass (build_apply.py): the bound claims and their verbatim "
        "evidence, synthesized once into a worked, cited implementation recipe. No finding ids._",
        "",
        "## Coverage", "", f"coverage: {coverage}", "", f"coverage_note: {coverage_note}", "",
        "## Worked Recipe", "", recipe.get("summary", "").strip(), "",
    ]
    for step in sorted(recipe["steps"], key=lambda s: s["order"]):
        cites = ", ".join(step.get("citations", []))
        lines.append(f"{step['order']}. {step['text'].strip()}  -- cite: [{cites}]")
        for d in step.get("derivations", []):
            frm = ", ".join(str(x) for x in d.get("from", []))
            lines.append(f"   - derived {d['token']} from [{frm}] -- {d.get('note', '').strip()}")
        for a in step.get("assumptions", []):
            lines.append(f"   - ASSUMPTION {a['token']}: {a['reason'].strip()}")
    lines += ["", "## Delivered Evidence Spans", ""]
    seen: set[str] = set()
    for c in bundle.claims:
        if c.locator in seen:
            continue
        seen.add(c.locator)
        lines += [f"### {c.locator}", "", "```", c.evidence_span, "```", ""]
    lines += [
        "## Cite or Flag", "",
        "Every formula, convention, and numeric constant in the recipe above is either cited to a "
        "reference locator or flagged as an explicit ASSUMPTION. Keep those citations in your code "
        "comments. Any value not supplied by a cited claim, the delivered evidence spans, or the task "
        "is flagged above -- do not silently choose one.",
    ]
    return "\n".join(lines) + "\n"


def main(argv: list[str] | None = None) -> int:
    import os

    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("problem")
    ap.add_argument("--out", type=Path, required=True)
    ap.add_argument("--manifest", default="slice.md",
                    help="manifest filename under <problem>/manifests/ (default slice.md); "
                         "use slice-tc.md for a task-conditioned re-selection arm")
    ap.add_argument("--model", default=RENDER_MODEL)
    ap.add_argument("--max-tokens", type=int, default=4000)
    args = ap.parse_args(argv)

    load_dotenv(ROOT / ".env")
    key = os.environ["DEEPSEEK_API_KEY"]
    bundle = build_bundle(args.problem, args.manifest)
    prompt = build_prompt(bundle)

    payload = {"model": args.model, "messages": [
        {"role": "system", "content": SYSTEM_PROMPT}, {"role": "user", "content": prompt}],
        "stream": False, "max_tokens": args.max_tokens, "thinking": {"type": "disabled"}}
    response = post_json(DEEPSEEK_URL, payload, key, timeout=600)
    raw = response["choices"][0]["message"]["content"] or ""

    dbg = args.out.parent / f"{args.problem}-apply-debug"
    dbg.mkdir(parents=True, exist_ok=True)
    (dbg / "response.raw.txt").write_text(raw, encoding="utf-8", newline="\n")
    (dbg / "prompt.txt").write_text(prompt, encoding="utf-8", newline="\n")
    try:
        recipe = _extract_json(raw)
    except (ValueError, json.JSONDecodeError) as e:
        print(f"MODEL DID NOT RETURN PARSEABLE JSON: {e}", file=sys.stderr)
        return 1

    errors = vg.validate_grounding(recipe, bundle)
    if errors:
        print("GROUNDING GATE FAILED — packet NOT written (fix pipeline, do not hand-edit):", file=sys.stderr)
        for e in errors:
            print(f"  {e}", file=sys.stderr)
        (dbg / "validation-errors.txt").write_text("\n".join(errors) + "\n", encoding="utf-8", newline="\n")
        (dbg / "recipe.failed.json").write_text(json.dumps(recipe, indent=2, sort_keys=True) + "\n", encoding="utf-8", newline="\n")
        return 1

    coverage, coverage_note = _coverage(recipe)
    packet = render_markdown(recipe, bundle, coverage, coverage_note)
    scan = vg.scan_rendered(packet, bundle, recipe)
    if scan:
        print("RENDERED PACKET SCAN FAILED — packet NOT written:", file=sys.stderr)
        for e in scan:
            print(f"  {e}", file=sys.stderr)
        (dbg / "scan-errors.txt").write_text("\n".join(scan) + "\n", encoding="utf-8", newline="\n")
        return 1

    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(packet, encoding="utf-8", newline="\n")
    meta = {
        "rendered_at": datetime.now(timezone.utc).isoformat(),
        "problem": args.problem, "model": args.model,
        "bound_claims": [{"finding_id": c.finding_id, "locator": c.locator,
                          "excerpt_sha256": c.excerpt_sha256} for c in bundle.claims],
        "coverage": coverage,
        "prompt_sha256": sha256_text(prompt), "response_sha256": sha256_text(raw),
        "recipe_sha256": sha256_text(json.dumps(recipe, sort_keys=True)),
        "packet_sha256": sha256_text(packet),
        "usage": response.get("usage"),
        "validation": "passed (validate_grounding + scan_rendered)",
    }
    (dbg / "recipe.json").write_text(json.dumps(recipe, indent=2, sort_keys=True) + "\n", encoding="utf-8", newline="\n")
    (args.out.with_suffix(".meta.json")).write_text(json.dumps(meta, indent=2, sort_keys=True) + "\n", encoding="utf-8", newline="\n")
    print(f"[build_apply] wrote {args.out}  coverage={coverage}  claims={len(bundle.claims)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
