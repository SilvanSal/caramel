"""PageIndex baseline prep for the SAME70 errata experiment.

This is a demo-layer adapter around the pinned PageIndex checkout under
``infra/pageindex/vendor/PageIndex``. It keeps the equal-source boundary tight:
the workspace is built only from ``demo/mcu_errata/extracted/*.txt``.

The extracted files are already page-tagged. Because PageIndex's open-source
builder accepts PDF or Markdown, not raw extracted text, the build step creates
a PageIndex-compatible workspace directly from those page markers. It performs
no LLM calls and no OCR/PDF re-ingestion.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import math
import os
import re
import sys
import time
import urllib.error
import urllib.request
from collections import Counter
from dataclasses import dataclass
from datetime import datetime, timezone
from pathlib import Path
from typing import Iterable


HERE = Path(__file__).resolve().parent
MCU = HERE.parent
ROOT = MCU.parent.parent
EXTRACTED = MCU / "extracted"
WORKSPACE = HERE / "pageindex" / "workspace"
METADATA = HERE / "pageindex" / "build-metadata.json"
SAMPLE_METADATA = HERE / "pageindex" / "sample-render-metadata.json"
QUERIES_V2 = HERE / "graphrag" / "queries-v2"
CONTEXTS = MCU / "arm-contexts"

PAGEINDEX_COMMIT = "f413c66fee0bfbb7291c389333f9cc1adac68d57"
PAGEINDEX_UPSTREAM = "https://github.com/VectifyAI/PageIndex"
PAGEINDEX_LICENSE = "MIT"
DEEPSEEK_CHAT_URL = "https://api.deepseek.com/chat/completions"

EXPECTED_SOURCES = {
    "SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt": "same70-datasheet",
    "SAM-E70-S70-V70-V71-Errata-DS80000767J.txt": "same70-errata",
}

SAMPLE_TASKS = ("T1", "T6", "T8")
TOKEN_RE = re.compile(r"[a-z0-9_]+")
PAGE_RE = re.compile(r"^\[\[page (\d+)\]\]\s*$", re.MULTILINE)


@dataclass(frozen=True)
class Page:
    doc_id: str
    doc_name: str
    page: int
    content: str


def sha256_text(text: str) -> str:
    return hashlib.sha256(text.encode("utf-8")).hexdigest()


def utc_now() -> str:
    return datetime.now(timezone.utc).isoformat()


def read_text(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def write_json(path: Path, data: object) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(data, indent=2, sort_keys=True) + "\n", encoding="utf-8", newline="\n")


def display_path(path: Path) -> str:
    try:
        return str(path.resolve().relative_to(ROOT))
    except ValueError:
        return str(path.resolve())


def load_env_file(path: Path | None) -> list[str]:
    if path is None or not path.is_file():
        return []
    names: list[str] = []
    for raw_line in path.read_text(encoding="utf-8").splitlines():
        line = raw_line.strip()
        if not line or line.startswith("#") or "=" not in line:
            continue
        name, value = line.split("=", 1)
        name = name.strip()
        value = value.strip().strip('"').strip("'")
        if name and name not in os.environ:
            os.environ[name] = value
            names.append(name)
    return names


def extracted_sources() -> list[Path]:
    sources = sorted(EXTRACTED.glob("*.txt"))
    names = {path.name for path in sources}
    expected = set(EXPECTED_SOURCES)
    if names != expected:
        raise RuntimeError(f"expected exactly {sorted(expected)} in {EXTRACTED}, found {sorted(names)}")
    return sources


def parse_pages(doc_id: str, doc_name: str, text: str) -> list[Page]:
    matches = list(PAGE_RE.finditer(text))
    if not matches:
        raise RuntimeError(f"no [[page N]] markers found in {doc_name}")
    pages: list[Page] = []
    for index, match in enumerate(matches):
        end = matches[index + 1].start() if index + 1 < len(matches) else len(text)
        content = text[match.start() : end].strip()
        pages.append(
            Page(
                doc_id=doc_id,
                doc_name=doc_name,
                page=int(match.group(1)),
                content=content,
            )
        )
    return pages


def page_title(page: Page) -> str:
    lines = [line.strip() for line in page.content.splitlines()]
    for line in lines[1:]:
        if line:
            return f"Page {page.page}: {line[:90]}"
    return f"Page {page.page}"


def build_structure(doc_id: str, doc_name: str, pages: list[Page]) -> list[dict[str, object]]:
    children: list[dict[str, object]] = []
    for page in pages:
        children.append(
            {
                "title": page_title(page),
                "node_id": f"{doc_id}-p{page.page:04d}",
                "start_index": page.page,
                "end_index": page.page,
            }
        )
    return [
        {
            "title": doc_name,
            "node_id": doc_id,
            "start_index": pages[0].page,
            "end_index": pages[-1].page,
            "nodes": children,
        }
    ]


def build_workspace() -> dict[str, object]:
    WORKSPACE.mkdir(parents=True, exist_ok=True)
    for old in WORKSPACE.glob("*.json"):
        old.unlink()

    meta: dict[str, object] = {}
    source_meta: list[dict[str, object]] = []
    for source in extracted_sources():
        doc_id = EXPECTED_SOURCES[source.name]
        text = read_text(source)
        pages = parse_pages(doc_id, source.name, text)
        doc = {
            "id": doc_id,
            "type": "pdf",
            "path": str(source.resolve()),
            "doc_name": source.name,
            "doc_description": "PageIndex-compatible tree built from the frozen extracted text pages.",
            "page_count": len(pages),
            "structure": build_structure(doc_id, source.name, pages),
            "pages": [{"page": page.page, "content": page.content} for page in pages],
        }
        write_json(WORKSPACE / f"{doc_id}.json", doc)
        meta[doc_id] = {
            "type": "pdf",
            "doc_name": source.name,
            "doc_description": doc["doc_description"],
            "path": str(source.resolve()),
            "page_count": len(pages),
        }
        source_meta.append(
            {
                "path": str(source.relative_to(ROOT)),
                "sha256": sha256_text(text),
                "bytes": len(text.encode("utf-8")),
                "pages": len(pages),
            }
        )

    write_json(WORKSPACE / "_meta.json", meta)
    metadata = {
        "built_at": "deterministic-zero-llm-build",
        "pageindex": {
            "upstream": PAGEINDEX_UPSTREAM,
            "license": PAGEINDEX_LICENSE,
            "pinned_commit": PAGEINDEX_COMMIT,
        },
        "source_discipline": "exactly demo/mcu_errata/extracted/*.txt; no PDFs, knowledge files, or generated sources",
        "tree_builder": "deterministic page-marker adapter for PageIndex-compatible workspace",
        "build_cost": {
            "llm_calls": 0,
            "input_tokens": 0,
            "output_tokens": 0,
            "cost_usd": 0.0,
            "note": "No LLM tree-building was run; the 3.4 MB datasheet was not sent to a model.",
        },
        "sources": source_meta,
    }
    write_json(METADATA, metadata)
    return metadata


def load_workspace_pages() -> list[Page]:
    if not (WORKSPACE / "_meta.json").is_file():
        build_workspace()
    pages: list[Page] = []
    for doc_path in sorted(WORKSPACE.glob("*.json")):
        if doc_path.name == "_meta.json":
            continue
        doc = json.loads(read_text(doc_path))
        for item in doc["pages"]:
            pages.append(
                Page(
                    doc_id=doc["id"],
                    doc_name=doc["doc_name"],
                    page=int(item["page"]),
                    content=str(item["content"]),
                )
            )
    return pages


def tokenize(text: str) -> list[str]:
    return TOKEN_RE.findall(text.lower())


class BM25:
    def __init__(self, pages: list[Page]):
        if not pages:
            raise RuntimeError("cannot rank an empty workspace")
        self.pages = pages
        self.tokens = [tokenize(page.content) for page in pages]
        self.lengths = [len(tokens) for tokens in self.tokens]
        self.avg_len = sum(self.lengths) / len(self.lengths)
        self.tf = [Counter(tokens) for tokens in self.tokens]
        df: Counter[str] = Counter()
        for tokens in self.tokens:
            df.update(set(tokens))
        n = len(pages)
        self.idf = {word: math.log((n - count + 0.5) / (count + 0.5) + 1.0) for word, count in df.items()}

    def query(self, text: str, k: int) -> list[tuple[float, Page]]:
        query_tokens = tokenize(text)
        scores: list[tuple[float, str, int, Page]] = []
        for tf, length, page in zip(self.tf, self.lengths, self.pages):
            score = 0.0
            for word in query_tokens:
                freq = tf.get(word, 0)
                if freq == 0:
                    continue
                score += self.idf.get(word, 0.0) * (freq * 2.5) / (freq + 1.5 * (1 - 0.75 + 0.75 * length / self.avg_len))
            if score > 0.0:
                scores.append((score, page.doc_id, page.page, page))
        scores.sort(key=lambda item: (-item[0], item[1], item[2]))
        return [(score, page) for score, _doc, _page_num, page in scores[:k]]


def add_neighbors(hits: list[tuple[float, Page]], pages: list[Page], radius: int) -> list[tuple[float, Page]]:
    if radius <= 0:
        return hits
    by_key = {(page.doc_id, page.page): page for page in pages}
    merged: dict[tuple[str, int], tuple[float, Page]] = {}
    for score, page in hits:
        for offset in range(-radius, radius + 1):
            key = (page.doc_id, page.page + offset)
            neighbor = by_key.get(key)
            if neighbor is None:
                continue
            neighbor_score = score if offset == 0 else score * 0.01
            if key not in merged or merged[key][0] < neighbor_score:
                merged[key] = (neighbor_score, neighbor)
    return sorted(merged.values(), key=lambda item: (item[1].doc_id, item[1].page))


def trim(text: str, limit: int) -> str:
    if len(text) <= limit:
        return text
    return text[:limit].rstrip() + "\n[...trimmed for sample render...]"


def citation(page: Page) -> str:
    if "Errata" in page.doc_name:
        return f"errata p{page.page}"
    if "DataSheet" in page.doc_name:
        return f"datasheet p{page.page}"
    return f"{page.doc_name} p{page.page}"


def render_excerpt_block(hits: list[tuple[float, Page]], per_page_chars: int) -> str:
    blocks: list[str] = []
    for score, page in hits:
        blocks.append(f"----- {citation(page)} (score={score:.2f}) -----")
        blocks.append(trim(page.content, per_page_chars))
        blocks.append("")
    return "\n".join(blocks).strip()


def approximate_tokens(text: str) -> int:
    return max(1, len(text) // 4)


def deepseek_chat(model: str, api_key: str, prompt: str, max_output_tokens: int) -> tuple[str, dict[str, object]]:
    payload = {
        "model": model,
        "messages": [{"role": "user", "content": prompt}],
        "stream": False,
        "temperature": 0,
        "max_tokens": max_output_tokens,
    }
    body = json.dumps(payload).encode("utf-8")
    request = urllib.request.Request(
        DEEPSEEK_CHAT_URL,
        data=body,
        headers={
            "Authorization": f"Bearer {api_key}",
            "Content-Type": "application/json",
        },
        method="POST",
    )
    started = time.time()
    try:
        with urllib.request.urlopen(request, timeout=180) as response:
            raw = response.read().decode("utf-8")
    except urllib.error.HTTPError as exc:
        detail = exc.read().decode("utf-8", errors="replace")
        raise RuntimeError(f"DeepSeek request failed: HTTP {exc.code}: {detail}") from exc
    data = json.loads(raw)
    text = data["choices"][0]["message"]["content"]
    usage = dict(data.get("usage") or {})
    usage.setdefault("estimated_prompt_tokens", approximate_tokens(prompt))
    usage["elapsed_seconds"] = round(time.time() - started, 3)
    usage["response_id"] = data.get("id")
    return text, usage


def synthesis_prompt(query: str, response_type: str, excerpts: str) -> str:
    return f"""You are rendering a SAMPLE PageIndex baseline context for a coding experiment.

Use only the retrieved source excerpts below. Do not use outside knowledge.
If an item is absent from the excerpts, write "not in sources".
Keep register names, byte offsets, bit positions, widths, base addresses,
pin/mux assignments, and errata workarounds explicit. Cite every factual
line with the source label shown in the excerpt header, e.g. [datasheet p51].

Query:
{query}

Response framing:
{response_type}

Retrieved PageIndex page excerpts:
{excerpts}
"""


def render_context(
    *,
    task_id: str,
    query: str,
    response_type: str,
    out_path: Path,
    model: str,
    api_key: str | None,
    k: int,
    neighbors: int,
    per_page_chars: int,
    max_output_tokens: int,
    no_llm: bool,
) -> dict[str, object]:
    pages = load_workspace_pages()
    hits = add_neighbors(BM25(pages).query(query, k), pages, neighbors)
    excerpts = render_excerpt_block(hits, per_page_chars)
    if no_llm:
        answer = "SAMPLE render used --no-llm; only retrieved PageIndex page excerpts are shown."
        usage: dict[str, object] = {
            "llm_calls": 0,
            "input_tokens": 0,
            "output_tokens": 0,
            "estimated_prompt_tokens": approximate_tokens(excerpts),
        }
    else:
        if not api_key:
            raise RuntimeError("DEEPSEEK_API_KEY is required for LLM-assisted PageIndex rendering")
        answer, raw_usage = deepseek_chat(
            model=model,
            api_key=api_key,
            prompt=synthesis_prompt(query, response_type, excerpts),
            max_output_tokens=max_output_tokens,
        )
        usage = {
            "llm_calls": 1,
            "input_tokens": raw_usage.get("prompt_tokens", raw_usage.get("estimated_prompt_tokens", 0)),
            "output_tokens": raw_usage.get("completion_tokens", 0),
            "total_tokens": raw_usage.get("total_tokens", 0),
            "raw_usage": raw_usage,
        }

    lines = [
        f"# PageIndex SAMPLE context ({task_id})",
        "",
        "SAMPLE ONLY - not frozen, not counted, and not a subject-run artifact.",
        "",
        "Query mode: PageIndex-compatible tree/page retrieval over extracted text",
        f"PageIndex pin: {PAGEINDEX_UPSTREAM} @ {PAGEINDEX_COMMIT}",
        "Source boundary: exactly demo/mcu_errata/extracted/*.txt",
        "Response framing: fact-retrieval; report only what the sources state; say 'not in sources' rather than guess",
        "",
        "## Query",
        "",
        query.strip(),
        "",
        "## PageIndex SAMPLE Answer",
        "",
        answer.strip(),
        "",
        "## Retrieval Trace",
        "",
    ]
    for score, page in hits:
        lines.append(f"- {citation(page)} score={score:.2f}")
    lines.extend(["", "## Retrieved Page Excerpts", "", excerpts, ""])
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text("\n".join(lines), encoding="utf-8", newline="\n")
    return {
        "task_id": task_id,
        "out": display_path(out_path),
        "query_sha256": sha256_text(query),
        "context_sha256": sha256_text(out_path.read_text(encoding="utf-8")),
        "retrieved_pages": [{"source": citation(page), "score": round(score, 4)} for score, page in hits],
        "usage": usage,
    }


def render_samples(args: argparse.Namespace) -> dict[str, object]:
    load_env_file(args.env_file)
    api_key = os.environ.get("DEEPSEEK_API_KEY")
    response_type = read_text(args.response_type_file)
    records = []
    for task_id in SAMPLE_TASKS:
        query = read_text(args.query_dir / f"{task_id}.txt")
        out_path = CONTEXTS / task_id / "PAGEINDEX-SAMPLE.md"
        records.append(
            render_context(
                task_id=task_id,
                query=query,
                response_type=response_type,
                out_path=out_path,
                model=args.model,
                api_key=api_key,
                k=args.k,
                neighbors=args.neighbors,
                per_page_chars=args.per_page_chars,
                max_output_tokens=args.max_output_tokens,
                no_llm=args.no_llm,
            )
        )
    metadata = {
        "rendered_at": utc_now(),
        "label": "SAMPLE - counted screen must re-render under its own freeze",
        "model": None if args.no_llm else args.model,
        "provider": None if args.no_llm else "deepseek",
        "env_requirement": "DEEPSEEK_API_KEY" if not args.no_llm else None,
        "pageindex_commit": PAGEINDEX_COMMIT,
        "tasks": records,
        "aggregate_usage": aggregate_usage(records),
    }
    write_json(SAMPLE_METADATA, metadata)
    return metadata


def aggregate_usage(records: Iterable[dict[str, object]]) -> dict[str, int]:
    total = {"llm_calls": 0, "input_tokens": 0, "output_tokens": 0, "total_tokens": 0}
    for record in records:
        usage = record["usage"]
        if isinstance(usage, dict):
            for key in total:
                value = usage.get(key, 0)
                if isinstance(value, int):
                    total[key] += value
    return total


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="cmd", required=True)

    sub.add_parser("build", help="build the deterministic PageIndex-compatible workspace")

    render = sub.add_parser("render", help="render one PageIndex SAMPLE context")
    render.add_argument("task_id", choices=SAMPLE_TASKS)
    render.add_argument("--query-file", type=Path, required=True)
    render.add_argument("--response-type-file", type=Path, default=QUERIES_V2 / "RESPONSE-TYPE.txt")
    render.add_argument("--out", type=Path, required=True)
    render.add_argument("--env-file", type=Path, default=ROOT / ".env")
    render.add_argument("--model", default="deepseek-v4-flash")
    render.add_argument("--k", type=int, default=10)
    render.add_argument("--neighbors", type=int, default=1)
    render.add_argument("--per-page-chars", type=int, default=3500)
    render.add_argument("--max-output-tokens", type=int, default=1800)
    render.add_argument("--no-llm", action="store_true")

    samples = sub.add_parser("render-samples", help="render T1/T6/T8 PAGEINDEX-SAMPLE contexts")
    samples.add_argument("--query-dir", type=Path, default=QUERIES_V2)
    samples.add_argument("--response-type-file", type=Path, default=QUERIES_V2 / "RESPONSE-TYPE.txt")
    samples.add_argument("--env-file", type=Path, default=ROOT / ".env")
    samples.add_argument("--model", default="deepseek-v4-flash")
    samples.add_argument("--k", type=int, default=10)
    samples.add_argument("--neighbors", type=int, default=1)
    samples.add_argument("--per-page-chars", type=int, default=3500)
    samples.add_argument("--max-output-tokens", type=int, default=1800)
    samples.add_argument("--no-llm", action="store_true")

    args = parser.parse_args(argv)
    if args.cmd == "build":
        metadata = build_workspace()
        print(json.dumps(metadata["build_cost"], indent=2, sort_keys=True))
        return 0
    if args.cmd == "render":
        load_env_file(args.env_file)
        record = render_context(
            task_id=args.task_id,
            query=read_text(args.query_file),
            response_type=read_text(args.response_type_file),
            out_path=args.out,
            model=args.model,
            api_key=os.environ.get("DEEPSEEK_API_KEY"),
            k=args.k,
            neighbors=args.neighbors,
            per_page_chars=args.per_page_chars,
            max_output_tokens=args.max_output_tokens,
            no_llm=args.no_llm,
        )
        print(json.dumps(record, indent=2, sort_keys=True))
        return 0
    if args.cmd == "render-samples":
        metadata = render_samples(args)
        print(json.dumps(metadata["aggregate_usage"], indent=2, sort_keys=True))
        return 0
    raise AssertionError(args.cmd)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
