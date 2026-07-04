"""Plain-RAG baseline arm for the SAME70 errata benchmark (qualification screen, arm RAG).

    python demo/mcu_errata/infra/rag_baseline.py query "CAN bit timing prescaler" --k 8
    python demo/mcu_errata/infra/rag_baseline.py bundle "task text..." --k 12 --out ctx.md

Standard chunk-and-query retrieval over the frozen extracted corpus (../extracted/*.txt):
fixed-size overlapping character chunks (page-tag aware) scored with Okapi BM25 (k1=1.5,
b=0.75 — the standard parameters). Deterministic: same corpus + query -> byte-identical
output (ties broken by chunk id). Stdlib only.

This arm is deliberately the honest "what you'd build instead": retrieval feeds the SAME
single-shot attested subject as every other arm. A dense/hybrid upgrade (local embeddings)
may be pinned at pre-registration; if added, it becomes RAG-v2 and both variants are reported.
"""
from __future__ import annotations

import argparse
import json
import math
import re
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
EXTRACTED = HERE.parent / "extracted"

CHUNK_CHARS = 1600
OVERLAP_CHARS = 200
K1 = 1.5
B = 0.75

_PAGE = re.compile(r"\[\[page (\d+)\]\]")
_TOKEN = re.compile(r"[a-z0-9_]+")


def tokenize(text: str) -> list[str]:
    return _TOKEN.findall(text.lower())


def chunk_corpus() -> list[dict]:
    """Fixed-size overlapping chunks over every extracted doc, tagged with doc + page."""
    chunks: list[dict] = []
    for doc in sorted(EXTRACTED.glob("*.txt")):
        text = doc.read_text(encoding="utf-8")
        page_at: list[tuple[int, int]] = [(m.start(), int(m.group(1))) for m in _PAGE.finditer(text)]

        def page_of(pos: int) -> int:
            page = 1
            for start, num in page_at:
                if start <= pos:
                    page = num
                else:
                    break
            return page

        step = CHUNK_CHARS - OVERLAP_CHARS
        for i, start in enumerate(range(0, max(len(text) - OVERLAP_CHARS, 1), step)):
            body = text[start : start + CHUNK_CHARS]
            if not body.strip():
                continue
            chunks.append(
                {
                    "id": f"{doc.stem}#c{i:05d}",
                    "doc": doc.name,
                    "page": page_of(start),
                    "text": body,
                }
            )
    return chunks


class BM25:
    """Okapi BM25 over pre-tokenized chunks. Deterministic ranking (score desc, id asc)."""

    def __init__(self, chunks: list[dict]):
        self.chunks = chunks
        self.tokens = [tokenize(c["text"]) for c in chunks]
        self.doc_len = [len(t) for t in self.tokens]
        self.avg_len = sum(self.doc_len) / len(self.doc_len)
        self.tf = [Counter(t) for t in self.tokens]
        df: Counter = Counter()
        for t in self.tokens:
            df.update(set(t))
        n = len(chunks)
        self.idf = {w: math.log((n - d + 0.5) / (d + 0.5) + 1.0) for w, d in df.items()}

    def query(self, text: str, k: int) -> list[tuple[float, dict]]:
        q = tokenize(text)
        scores: list[tuple[float, str, dict]] = []
        for tf, dl, chunk in zip(self.tf, self.doc_len, self.chunks):
            s = 0.0
            for w in q:
                if w not in tf:
                    continue
                f = tf[w]
                s += self.idf.get(w, 0.0) * (f * (K1 + 1)) / (f + K1 * (1 - B + B * dl / self.avg_len))
            if s > 0.0:
                scores.append((s, chunk["id"], chunk))
        scores.sort(key=lambda t: (-t[0], t[1]))
        return [(s, c) for s, _cid, c in scores[:k]]


def render_bundle(hits: list[tuple[float, dict]]) -> str:
    """Retrieved-context block appended to the subject bundle (RAG-arm packet equivalent)."""
    lines = [
        "# Retrieved documentation excerpts (chunk-and-query baseline)",
        "",
        "(Top-scoring excerpts from the device documentation for this task. Retrieval is",
        "lexical; excerpts may be incomplete or out of context.)",
        "",
    ]
    for score, c in hits:
        lines.append(f"----- excerpt {c['id']} ({c['doc']}, ~page {c['page']}, bm25={score:.2f}) -----")
        lines.append(c["text"].strip())
        lines.append("")
    return "\n".join(lines)


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("mode", choices=["query", "bundle", "stats"])
    ap.add_argument("text", nargs="?", default="")
    ap.add_argument("--k", type=int, default=8)
    ap.add_argument("--out", type=Path, default=None)
    args = ap.parse_args()

    chunks = chunk_corpus()
    if args.mode == "stats":
        by_doc = Counter(c["doc"] for c in chunks)
        print(json.dumps({"chunks": len(chunks), "by_doc": dict(sorted(by_doc.items()))}, indent=2))
        return 0

    index = BM25(chunks)
    hits = index.query(args.text, args.k)
    if args.mode == "query":
        for score, c in hits:
            first = c["text"].strip().splitlines()[0][:100] if c["text"].strip() else ""
            print(f"{score:8.3f}  {c['id']}  (~p{c['page']})  {first}")
        return 0

    bundle = render_bundle(hits)
    if args.out:
        args.out.write_text(bundle, encoding="utf-8", newline="\n")
        print(f"wrote {args.out} ({len(bundle):,} chars, {len(hits)} excerpts)")
    else:
        print(bundle)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
