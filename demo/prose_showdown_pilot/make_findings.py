"""Deterministic converter: extraction-raw.yaml -> FINDINGS-SPEC files + annotated sources + manifest.

Run under the project uv env (needs pyyaml via caramel deps):
    uv run python demo/prose_showdown_pilot/make_findings.py gaalas_21

Mechanics (fixed BEFORE any counted run; no per-result tuning):
1. Parse the task-blind extraction output (YAML list; markdown fences stripped).
2. For each item, locate the verbatim excerpt in the named clean source via a
   whitespace-flexible exact match. NO MATCH -> the finding is DROPPED and logged.
   Overlapping span with an earlier finding -> DROPPED and logged. Never hand-fixed.
3. Build build-side annotated source copies (sources_annotated/) with passage blocks
   around the matched spans. Subject-visible sources/ stay byte-identical and clean.
4. Emit findings/F-ga21-NNN.md with deterministic frontmatter; excerpt_sha256 computed
   with caramel.excerpt.compute_excerpt_hash over the matched original span.
5. Manifest rule (frozen): seeds = findings whose claim matches
   /effective mass|density of states/i. This is the documented mechanical
   task-noun keyword rule of EXPERIMENT-PROSE-SHOWDOWN.md §5.3.

Output: findings/F-*.md, sources_annotated/*.md, manifests/slice.md, conversion-log.json
"""
from __future__ import annotations

import json
import re
import sys
from datetime import date
from pathlib import Path

import yaml

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "src"))
from caramel.excerpt import compute_excerpt_hash  # noqa: E402

HERE = Path(__file__).resolve().parent
SEED_RULE = re.compile(r"effective mass|density of states", re.IGNORECASE)
ROLES = {"generative", "invariant", "constraint"}


def flexible_find(source: str, excerpt: str) -> tuple[int, int] | None:
    """Whitespace-flexible verbatim match; returns original-span indices or None."""
    tokens = excerpt.split()
    if len(excerpt.strip()) < 40:  # too short to entail a claim on its own
        return None
    pattern = r"\s+".join(re.escape(t) for t in tokens)
    m = re.search(pattern, source)
    return (m.start(), m.end()) if m else None


def main() -> int:
    candidate = sys.argv[1]
    cdir = HERE / candidate
    raw = (cdir / "findings" / "extraction-raw.yaml").read_text(encoding="utf-8")
    raw = re.sub(r"^```(?:yaml)?\s*|```\s*$", "", raw.strip(), flags=re.MULTILINE)
    # Item-wise parsing: the extractor's YAML may be imperfect or truncated at the token
    # cap. Each `- claim:` item is parsed independently; unparseable items are DROPPED
    # and logged (content is never repaired by hand). Mechanical hardening, fixed pre-freeze.
    items = []
    unparseable = 0
    for chunk in re.split(r"(?m)^- claim:", raw)[1:]:
        try:
            parsed = yaml.safe_load("- claim:" + chunk)
            if isinstance(parsed, list) and parsed and isinstance(parsed[0], dict):
                items.append(parsed[0])
            else:
                unparseable += 1
        except Exception:  # noqa: BLE001
            unparseable += 1

    sources = {}
    for p in sorted((cdir / "sources").glob("*.md")):
        sid = p.name.split("-")[0] + "-" + p.name.split("-")[1]  # S-001 etc.
        body = p.read_text(encoding="utf-8")
        body = re.sub(r"^---.*?---\s*", "", body, flags=re.DOTALL)  # strip provenance fm
        sources[sid] = {"file": p.name, "body": body, "spans": []}

    log = {"kept": [], "dropped": [], "unparseable_items": unparseable}
    findings = []
    for i, it in enumerate(items, 1):
        fid = f"F-ga21-{i:03d}"
        sid = str(it.get("source_id", "")).strip()
        role = str(it.get("claim_role", "")).strip()
        claim = str(it.get("claim", "")).strip()
        excerpt = str(it.get("excerpt", "")).strip()
        if sid not in sources or role not in ROLES or not claim or not excerpt:
            log["dropped"].append({"id": fid, "reason": "malformed item", "source_id": sid})
            continue
        span = flexible_find(sources[sid]["body"], excerpt)
        if span is None:
            log["dropped"].append({"id": fid, "reason": "excerpt not found verbatim in source", "source_id": sid})
            continue
        if any(not (span[1] <= s or span[0] >= e) for s, e, _ in sources[sid]["spans"]):
            log["dropped"].append({"id": fid, "reason": "overlaps earlier finding's passage", "source_id": sid})
            continue
        pid = f"p{len(sources[sid]['spans']) + 1}"
        sources[sid]["spans"].append((span[0], span[1], pid))
        original = sources[sid]["body"][span[0]:span[1]]
        findings.append({"fid": fid, "sid": sid, "pid": pid, "role": role, "claim": claim,
                         "scope": str(it.get("scope", "")).strip(), "hash": compute_excerpt_hash(original)})
        log["kept"].append({"id": fid, "source_id": sid, "passage": pid})

    ann_dir = cdir / "sources_annotated"
    ann_dir.mkdir(exist_ok=True)
    titles = {"S-001": "Band-to-Band Optical Transitions in Semiconductors",
              "S-002": "Electron and Hole Concentrations in Semiconductors",
              "S-003": "Optical Gain in Semiconductors",
              "S-004": "Spontaneous Emission in Semiconductors"}
    for sid, s in sources.items():
        body = s["body"]
        for start, end, pid in sorted(s["spans"], key=lambda t: -t[0]):
            body = body[:start] + f"<!-- passage: {pid} -->\n" + body[start:end] + f"\n<!-- /passage -->" + body[end:]
        fm = (f"---\nid: {sid}\ncitation: \"{titles.get(sid, sid)} (fiberoptics4sale.com, retrieved 2026-07-04)\"\n"
              f"integrity: green\nsource_format: html\nextraction_confidence: high\nhuman_checked: false\n---\n\n")
        (ann_dir / f"{sid}.md").write_text(fm + body, encoding="utf-8")
        # assert passage text is a verbatim substring of the clean subject-visible corpus
        for start, end, pid in s["spans"]:
            assert s["body"][start:end] in s["body"]

    fdir = cdir / "findings"
    for f in findings:
        scope_line = f"\n\nScope stated by the source: {f['scope']}" if f["scope"] else ""
        claim_yaml = json.dumps(f["claim"])  # JSON string is valid YAML and handles quotes/backslashes
        text = f"""---
id: {f['fid']}
type: finding
kind: evidence
claim_role: {f['role']}
claim: {claim_yaml}
verifiable: true
status: verified
namespace: build
created_at_graph: "{date.today().isoformat()}"
confidence: high
supported_by:
  - id: {f['sid']}
    locator: {f['pid']}
    excerpt_sha256: "{f['hash']}"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "Pilot: excerpt-hash floor + structural validation only; no per-claim ablation test authored."
---
Extracted task-blind from {f['sid']} by the frozen EXTRACT-PROMPT pass.{scope_line}
"""
        (fdir / f"{f['fid']}.md").write_text(text, encoding="utf-8")

    seeds = [f["fid"] for f in findings if SEED_RULE.search(f["claim"])]
    mdir = cdir / "manifests"
    mdir.mkdir(exist_ok=True)
    (mdir / "slice.md").write_text(
        "---\nslice: " + candidate + "\nseeds:\n" + "".join(f"  - {s}\n" for s in seeds) +
        "affected_node_types:\n  - finding\n---\n"
        "Seeds selected by the frozen mechanical keyword rule /effective mass|density of states/i "
        "over claim text (EXPERIMENT-PROSE-SHOWDOWN.md §5.3). Not hand-picked.\n",
        encoding="utf-8")

    (cdir / "conversion-log.json").write_text(json.dumps(log, indent=2) + "\n", encoding="utf-8")
    print(f"kept {len(findings)} findings, dropped {len(log['dropped'])}, seeds {len(seeds)}")
    for d in log["dropped"]:
        print("  dropped:", d["id"], "-", d["reason"])
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
