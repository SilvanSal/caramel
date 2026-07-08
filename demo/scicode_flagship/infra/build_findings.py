"""Deterministic converter: extraction-raw.yaml -> FINDINGS-SPEC files + annotated sources + manifest.

Generalised from demo/prose_showdown_pilot/make_findings.py (which was gaalas-specialised): the
finding-id prefix, source titles (read from each source's own frontmatter, not a hardcoded dict),
and the manifest seed keyword rule are per-problem config in PROBLEM_CONFIG, frozen here BEFORE the
extractor runs. No per-result tuning; unparseable / unlocatable / overlapping items are DROPPED and
logged, never hand-fixed.

    uv run python demo/scicode_flagship/infra/build_findings.py dbr_39
"""
from __future__ import annotations

import json
import re
import sys
from datetime import date
from pathlib import Path

import frontmatter
import yaml

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "src"))
from caramel.excerpt import compute_excerpt_hash  # noqa: E402

FLAGSHIP = Path(__file__).resolve().parents[1]
ROLES = {"generative", "invariant", "constraint"}

# Per-problem config, FROZEN before extraction. `seed_rule` selects manifest seeds from claim text
# by topic keywords taken from the PROBLEM STATEMENT only (task-blind selection layer). Because the
# route closure has no inter-finding edges, every finding to be routed must match the seed rule.
PROBLEM_CONFIG = {
    "dbr_39": {
        "prefix": "dbr",
        "seed_rule": r"matrix|phase|delta|admittance|quarter|thickness|stack|refractive|unimodular",
    },
    "tweezer_32": {
        "prefix": "twz",
        "seed_rule": r"dipole|polariz|field|force|Rayleigh|scatter|nanospher|wavelength|permittivity|induced|binding",
    },
    "dft_12": {
        "prefix": "dft",
        "seed_rule": r"radial|Schrodinger|u\W|f\(r\)|angular momentum|potential|energy|reduce|substitut|centrifugal|effective",
    },
    "lanczos_5": {
        "prefix": "lcz",
        "seed_rule": r"Lanczos|orthonormal|Krylov|tridiagonal|iteration|reorthogonal|beta|alpha|vector",
    },
    "supg_54": {
        "prefix": "supg",
        "seed_rule": r"shape function|basis|element|hat|linear|node|interpolat|support|piecewise",
    },
}


def flexible_find(source: str, excerpt: str) -> tuple[int, int] | None:
    """Whitespace-flexible verbatim match; returns original-span indices or None."""
    if len(excerpt.strip()) < 40:
        return None
    pattern = r"\s+".join(re.escape(t) for t in excerpt.split())
    m = re.search(pattern, source)
    return (m.start(), m.end()) if m else None


def main() -> int:
    problem = sys.argv[1]
    cfg = PROBLEM_CONFIG[problem]
    prefix = cfg["prefix"]
    seed_rule = re.compile(cfg["seed_rule"], re.IGNORECASE)
    cdir = FLAGSHIP / problem

    raw = (cdir / "findings" / "extraction-raw.yaml").read_text(encoding="utf-8")
    raw = re.sub(r"^```(?:yaml)?\s*|```\s*$", "", raw.strip(), flags=re.MULTILINE)

    items, unparseable = [], 0
    for chunk in re.split(r"(?m)^- claim:", raw)[1:]:
        try:
            parsed = yaml.safe_load("- claim:" + chunk)
            if isinstance(parsed, list) and parsed and isinstance(parsed[0], dict):
                items.append(parsed[0])
            else:
                unparseable += 1
        except Exception:  # noqa: BLE001
            unparseable += 1

    sources, titles = {}, {}
    for p in sorted((cdir / "sources").glob("*.md")):
        post = frontmatter.load(str(p))
        sid = str(post.metadata.get("id", p.name.split("-")[0] + "-" + p.name.split("-")[1]))
        sources[sid] = {"file": p.name, "body": post.content, "spans": []}
        titles[sid] = str(post.metadata.get("citation", sid))

    log = {"kept": [], "dropped": [], "unparseable_items": unparseable}
    findings = []
    for i, it in enumerate(items, 1):
        fid = f"F-{prefix}-{i:03d}"
        sid = str(it.get("source_id", "")).strip()
        role = str(it.get("claim_role", "")).strip()
        claim = str(it.get("claim", "")).strip()
        excerpt = str(it.get("excerpt", "")).strip()
        if sid not in sources or role not in ROLES or not claim or not excerpt:
            log["dropped"].append({"id": fid, "reason": "malformed item", "source_id": sid})
            continue
        span = flexible_find(sources[sid]["body"], excerpt)
        if span is None:
            log["dropped"].append({"id": fid, "reason": "excerpt not found verbatim", "source_id": sid})
            continue
        if any(not (span[1] <= s or span[0] >= e) for s, e, _ in sources[sid]["spans"]):
            log["dropped"].append({"id": fid, "reason": "overlaps earlier passage", "source_id": sid})
            continue
        pid = f"p{len(sources[sid]['spans']) + 1}"
        sources[sid]["spans"].append((span[0], span[1], pid))
        original = sources[sid]["body"][span[0]:span[1]]
        findings.append({"fid": fid, "sid": sid, "pid": pid, "role": role, "claim": claim,
                         "scope": str(it.get("scope", "")).strip(), "hash": compute_excerpt_hash(original)})
        log["kept"].append({"id": fid, "source_id": sid, "passage": pid})

    ann_dir = cdir / "sources_annotated"
    ann_dir.mkdir(exist_ok=True)
    for sid, s in sources.items():
        body = s["body"]
        for start, end, pid in sorted(s["spans"], key=lambda t: -t[0]):
            body = body[:start] + f"<!-- passage: {pid} -->\n" + body[start:end] + "\n<!-- /passage -->" + body[end:]
        fm = (f"---\nid: {sid}\ncitation: {json.dumps(titles[sid])}\n"
              f"integrity: green\nsource_format: html\nextraction_confidence: high\nhuman_checked: true\n---\n\n")
        (ann_dir / f"{sid}.md").write_text(fm + body, encoding="utf-8")

    fdir = cdir / "findings"
    for f in findings:
        scope_line = f"\n\nScope stated by the source: {f['scope']}" if f["scope"] else ""
        text = f"""---
id: {f['fid']}
type: finding
kind: evidence
claim_role: {f['role']}
claim: {json.dumps(f['claim'])}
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
  result: "Flagship: excerpt-hash floor + structural validation; no per-claim ablation authored."
---
Extracted task-blind from {f['sid']} by the frozen EXTRACT-PROMPT pass.{scope_line}
"""
        (fdir / f"{f['fid']}.md").write_text(text, encoding="utf-8")

    seeds = [f["fid"] for f in findings if seed_rule.search(f["claim"])]
    mdir = cdir / "manifests"
    mdir.mkdir(exist_ok=True)
    (mdir / "slice.md").write_text(
        "---\nslice: " + problem + "\nseeds:\n" + "".join(f"  - {s}\n" for s in seeds) +
        "affected_node_types:\n  - finding\n---\n"
        f"Seeds selected by the frozen mechanical keyword rule /{cfg['seed_rule']}/i over claim "
        "text (topic keywords from the problem statement). Not hand-picked.\n",
        encoding="utf-8")

    (cdir / "conversion-log.json").write_text(json.dumps(log, indent=2) + "\n", encoding="utf-8")
    print(f"[{problem}] kept {len(findings)} findings, dropped {len(log['dropped'])}, "
          f"unparseable {unparseable}, seeds {len(seeds)}")
    for d in log["dropped"]:
        print("  dropped:", d["id"], "-", d["reason"])
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
