"""In-corpus recall backstop for named coverage residuals.

Demo-layer only: navigates the two extracted SAME70 corpus files and proposes a
candidate fact. It never writes findings, packets, manifests, or counted contexts.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import sys
from dataclasses import dataclass
from datetime import datetime, timezone
from pathlib import Path
from typing import Protocol


HERE = Path(__file__).resolve().parent
MCU = HERE.parent
ROOT = MCU.parent.parent
EXTRACTED = MCU / "extracted"
NATIVE_WORKSPACE = HERE / "pageindex" / "native-workspace"
RESULT_DIR = MCU / "experiment" / "recall-backstop"
VENDOR = HERE / "pageindex" / "vendor" / "PageIndex"

MODEL = "deepseek/deepseek-v4-flash"
PAGEINDEX_COMMIT = "f413c66fee0bfbb7291c389333f9cc1adac68d57"
PAGEINDEX_UPSTREAM = "https://github.com/VectifyAI/PageIndex"

EXPECTED_SOURCES = {
    "SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt": "same70-datasheet",
    "SAM-E70-S70-V70-V71-Errata-DS80000767J.txt": "same70-errata",
}


class RecallBackstopError(RuntimeError):
    """Raised when the recall backstop cannot run under the declared boundary."""


@dataclass(frozen=True)
class Selection:
    """Pages selected by tree navigation for one source document."""

    doc_id: str
    doc_name: str
    pages: str
    reason: str


@dataclass(frozen=True)
class PageExcerpt:
    """A fetched source page used as evidence for candidate synthesis."""

    doc_id: str
    doc_name: str
    page: int
    content: str

    @property
    def locator(self) -> str:
        """Return the report-style page locator for this excerpt."""
        if "Errata" in self.doc_name:
            return f"errata p{self.page}"
        if "DataSheet" in self.doc_name:
            return f"datasheet p{self.page}"
        return f"{self.doc_name} p{self.page}"


@dataclass(frozen=True)
class Usage:
    """LLM usage telemetry for a run."""

    llm_calls: int = 0
    input_tokens: int = 0
    output_tokens: int = 0
    total_tokens: int = 0
    errors: int = 0
    cost_usd: float | None = None


@dataclass(frozen=True)
class NavigationResult:
    """Page selections, fetched excerpts, and model usage from navigation."""

    selections: list[Selection]
    excerpts: list[PageExcerpt]
    usage: Usage


class Navigator(Protocol):
    """Select source pages and return the excerpts used for synthesis."""

    def navigate(self, residual: str) -> NavigationResult:
        """Navigate the corpus for a residual string."""


def utc_now() -> str:
    """Return a stable UTC timestamp string for metadata."""
    return datetime.now(timezone.utc).isoformat()


def sha256_text(text: str) -> str:
    """Hash UTF-8 text for run metadata."""
    return hashlib.sha256(text.encode("utf-8")).hexdigest()


def write_json(path: Path, data: object) -> None:
    """Write sorted, LF-pinned JSON."""
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(
        json.dumps(data, indent=2, sort_keys=True) + "\n",
        encoding="utf-8",
        newline="\n",
    )


def load_env_file(path: Path) -> list[str]:
    """Load simple KEY=VALUE lines without logging secrets."""
    if not path.is_file():
        return []
    loaded: list[str] = []
    for raw_line in path.read_text(encoding="utf-8").splitlines():
        line = raw_line.strip()
        if not line or line.startswith("#") or "=" not in line:
            continue
        name, value = line.split("=", 1)
        name = name.strip()
        if name and name not in os.environ:
            os.environ[name] = value.strip().strip('"').strip("'")
            loaded.append(name)
    return loaded


def validate_corpus_boundary() -> list[dict[str, object]]:
    """Ensure the backstop sees exactly the two extracted corpus files."""
    sources = sorted(EXTRACTED.glob("*.txt"))
    names = {path.name for path in sources}
    expected = set(EXPECTED_SOURCES)
    if names != expected:
        raise RecallBackstopError(
            f"expected exactly {sorted(expected)} in {EXTRACTED}, found {sorted(names)}"
        )
    metadata: list[dict[str, object]] = []
    for source in sources:
        text = source.read_text(encoding="utf-8")
        metadata.append(
            {
                "path": str(source.resolve().relative_to(ROOT)),
                "doc_id": EXPECTED_SOURCES[source.name],
                "sha256": sha256_text(text),
                "bytes": len(text.encode("utf-8")),
            }
        )
    return metadata


def _json_from_model(text: str) -> dict[str, object]:
    stripped = text.strip()
    if stripped.startswith("```"):
        stripped = re.sub(r"^```(?:json)?\s*", "", stripped)
        stripped = re.sub(r"\s*```$", "", stripped)
    try:
        parsed = json.loads(stripped)
    except json.JSONDecodeError:
        match = re.search(r"\{.*\}", stripped, flags=re.DOTALL)
        if match is None:
            raise RecallBackstopError(f"model did not return JSON: {text[:200]}")
        parsed = json.loads(match.group(0))
    if not isinstance(parsed, dict):
        raise RecallBackstopError("model JSON result must be an object")
    return parsed


def _trim(text: str, limit: int) -> str:
    if len(text) <= limit:
        return text
    return text[:limit].rstrip() + "\n[...trimmed...]"


def _excerpt_block(excerpts: list[PageExcerpt], per_page_chars: int) -> str:
    blocks: list[str] = []
    for excerpt in excerpts:
        blocks.append(f"----- {excerpt.locator} -----")
        blocks.append(_trim(excerpt.content, per_page_chars))
        blocks.append("")
    return "\n".join(blocks).strip()


def _quote_is_verbatim(quote: str, excerpts: list[PageExcerpt]) -> bool:
    normalized_quote = " ".join(quote.split())
    if not normalized_quote:
        return False
    for excerpt in excerpts:
        if normalized_quote in " ".join(excerpt.content.split()):
            return True
    return False


def _find_quote_locator(quote: str, excerpts: list[PageExcerpt]) -> str | None:
    normalized_quote = " ".join(quote.split())
    for excerpt in excerpts:
        if normalized_quote in " ".join(excerpt.content.split()):
            return excerpt.locator
    return None


class UsageMeter:
    """Wrap LiteLLM calls made by PageIndex utilities and tally usage."""

    def __init__(self) -> None:
        self.calls = 0
        self.input_tokens = 0
        self.output_tokens = 0
        self.total_tokens = 0
        self.errors = 0
        self.cost_usd = 0.0
        self.cost_available = False

    def record(self, response: object, litellm_module: object) -> None:
        self.calls += 1
        usage = getattr(response, "usage", None)
        if usage is not None:
            self.input_tokens += int(getattr(usage, "prompt_tokens", 0) or 0)
            self.output_tokens += int(getattr(usage, "completion_tokens", 0) or 0)
            self.total_tokens += int(getattr(usage, "total_tokens", 0) or 0)
        completion_cost = getattr(litellm_module, "completion_cost", None)
        if completion_cost is None:
            return
        try:
            cost = completion_cost(completion_response=response)
        except (TypeError, ValueError, KeyError, AttributeError):
            return
        if cost is not None:
            self.cost_available = True
            self.cost_usd += float(cost)

    def as_usage(self) -> Usage:
        return Usage(
            llm_calls=self.calls,
            input_tokens=self.input_tokens,
            output_tokens=self.output_tokens,
            total_tokens=self.total_tokens,
            errors=self.errors,
            cost_usd=round(self.cost_usd, 8) if self.cost_available else None,
        )


def _install_usage_meter(litellm_module: object, pi_utils: object) -> UsageMeter:
    meter = UsageMeter()
    real_completion = litellm_module.completion
    real_acompletion = litellm_module.acompletion

    def wrapped_completion(*args: object, **kwargs: object) -> object:
        try:
            response = real_completion(*args, **kwargs)
        except Exception:
            meter.errors += 1
            raise
        meter.record(response, litellm_module)
        return response

    async def wrapped_acompletion(*args: object, **kwargs: object) -> object:
        try:
            response = await real_acompletion(*args, **kwargs)
        except Exception:
            meter.errors += 1
            raise
        meter.record(response, litellm_module)
        return response

    litellm_module.completion = wrapped_completion
    litellm_module.acompletion = wrapped_acompletion
    pi_utils.litellm.completion = wrapped_completion
    pi_utils.litellm.acompletion = wrapped_acompletion
    return meter


class NativePageIndexNavigator:
    """Navigate the D2 native PageIndex tree without rebuilding it."""

    def __init__(self, *, model: str = MODEL, workspace: Path = NATIVE_WORKSPACE) -> None:
        self.model = model
        self.workspace = workspace

    def navigate(self, residual: str) -> NavigationResult:
        """Select pages using native tree structure and fetch PageIndex excerpts."""
        validate_corpus_boundary()
        docs = self._load_docs()
        if not docs:
            raise RecallBackstopError(
                f"native PageIndex workspace is empty at {self.workspace}; run D2 build explicitly"
            )
        load_env_file(ROOT / ".env")
        if not os.environ.get("DEEPSEEK_API_KEY"):
            raise RecallBackstopError("DEEPSEEK_API_KEY is required for native PageIndex navigation")

        pi_utils, retrieve, remove_fields, litellm_module = self._load_pageindex_modules()
        meter = _install_usage_meter(litellm_module, pi_utils)

        selections: list[Selection] = []
        excerpts: list[PageExcerpt] = []
        for doc_id in sorted(docs):
            doc = docs[doc_id]
            selection = self._select_pages(doc, residual, pi_utils, remove_fields)
            selections.append(selection)
            excerpts.extend(self._fetch_pages(doc, selection.pages, retrieve))

        excerpts.sort(key=lambda item: (item.doc_id, item.page))
        return NavigationResult(selections=selections, excerpts=excerpts, usage=meter.as_usage())

    def _load_pageindex_modules(self) -> tuple[object, object, object, object]:
        if str(VENDOR) not in sys.path:
            sys.path.insert(0, str(VENDOR))
        import litellm  # noqa: PLC0415
        import pageindex.utils as pi_utils  # noqa: PLC0415
        from pageindex.retrieve import get_page_content  # noqa: PLC0415
        from pageindex.utils import remove_fields  # noqa: PLC0415

        return pi_utils, get_page_content, remove_fields, litellm

    def _load_docs(self) -> dict[str, dict[str, object]]:
        docs: dict[str, dict[str, object]] = {}
        if not self.workspace.is_dir():
            return docs
        for doc_path in sorted(self.workspace.glob("*.json")):
            if doc_path.name == "_meta.json":
                continue
            doc = json.loads(doc_path.read_text(encoding="utf-8"))
            if isinstance(doc, dict):
                docs[str(doc["id"])] = doc
        return docs

    def _select_pages(
        self,
        doc: dict[str, object],
        residual: str,
        pi_utils: object,
        remove_fields: object,
    ) -> Selection:
        structure = remove_fields(doc.get("structure", []), fields=["text"])
        prompt = SELECT_PROMPT.format(
            doc_name=doc["doc_name"],
            doc_description=doc.get("doc_description", ""),
            structure=json.dumps(structure, ensure_ascii=False),
            residual=residual,
        )
        raw = pi_utils.llm_completion(model=self.model, prompt=prompt)
        parsed = _json_from_model(str(raw))
        return Selection(
            doc_id=str(doc["id"]),
            doc_name=str(doc["doc_name"]),
            pages=str(parsed.get("pages", "") or "").strip(),
            reason=str(parsed.get("reason", "") or "").strip(),
        )

    def _fetch_pages(self, doc: dict[str, object], pages: str, get_page_content: object) -> list[PageExcerpt]:
        if not pages:
            return []
        docs_map = {str(doc["id"]): doc}
        raw = get_page_content(docs_map, str(doc["id"]), pages)
        try:
            parsed = json.loads(raw)
        except json.JSONDecodeError:
            return []
        if not isinstance(parsed, list):
            return []
        excerpts: list[PageExcerpt] = []
        for item in parsed:
            if not isinstance(item, dict):
                continue
            excerpts.append(
                PageExcerpt(
                    doc_id=str(doc["id"]),
                    doc_name=str(doc["doc_name"]),
                    page=int(item["page"]),
                    content=str(item["content"]),
                )
            )
        return excerpts


SELECT_PROMPT = """You are navigating a native PageIndex document tree for a Caramel coverage residual.

You get only the tree structure: section titles, node ids, page ranges, and summaries. Select the
tight source pages likely to state the residual fact. Prefer at most 8 pages unless a compact range
is unavoidable.

If the residual asks for a base address, first navigate to product mapping, memory map, or system
controller/peripheral mapping pages. Register summary pages usually state offsets within a
peripheral, not the peripheral base address; include them only if they are the sole plausible place
or as a supplement to a mapping page.

Document: {doc_name}
Description: {doc_description}

Tree structure JSON:
{structure}

Residual:
{residual}

Return ONLY JSON:
{{"pages": "<comma-separated page numbers and/or N-M ranges>", "reason": "<one sentence>"}}
If no page is relevant, return {{"pages": "", "reason": "no relevant section in this document"}}.
"""


SYNTHESIS_PROMPT = """You are the in-corpus recall backstop for Caramel.

Use ONLY the retrieved page excerpts. Do not use reports, packets, previous findings, or outside
knowledge. A FOUND answer is only allowed when the excerpts contain a verbatim quote that directly
states the residual fact. Otherwise return NOT_FOUND_IN_CORPUS.

Residual:
{residual}

Retrieved excerpts:
{excerpts}

Return ONLY JSON in one of these forms:
{{
  "outcome": "FOUND",
  "candidate_fact": "<one sentence>",
  "quote": "<verbatim contiguous source quote>",
  "locator": "<datasheet pN or errata pN>",
  "notes": "<brief caveat if needed>"
}}
or
{{
  "outcome": "NOT_FOUND_IN_CORPUS",
  "notes": "<why the excerpts do not state the residual>"
}}
"""


def synthesize_candidate(
    residual: str,
    navigation: NavigationResult,
    *,
    model: str = MODEL,
    per_page_chars: int = 6000,
) -> tuple[dict[str, object], Usage]:
    """Use LiteLLM via PageIndex utilities to synthesize a candidate JSON result."""
    if not navigation.excerpts:
        return {"outcome": "NOT_FOUND_IN_CORPUS", "notes": "No pages retrieved."}, Usage()
    load_env_file(ROOT / ".env")
    if not os.environ.get("DEEPSEEK_API_KEY"):
        raise RecallBackstopError("DEEPSEEK_API_KEY is required for candidate synthesis")
    if str(VENDOR) not in sys.path:
        sys.path.insert(0, str(VENDOR))
    import litellm  # noqa: PLC0415
    import pageindex.utils as pi_utils  # noqa: PLC0415

    meter = _install_usage_meter(litellm, pi_utils)
    prompt = SYNTHESIS_PROMPT.format(
        residual=residual,
        excerpts=_excerpt_block(navigation.excerpts, per_page_chars),
    )
    raw = pi_utils.llm_completion(model=model, prompt=prompt)
    parsed = _json_from_model(str(raw))
    parsed["raw_model_output"] = str(raw)
    return parsed, meter.as_usage()


def run_backstop(
    residual: str,
    *,
    navigator: Navigator | None = None,
    model: str = MODEL,
) -> dict[str, object]:
    """Run navigation plus candidate synthesis for one coverage residual."""
    source_meta = validate_corpus_boundary()
    actual_navigator = navigator or NativePageIndexNavigator(model=model)
    navigation = actual_navigator.navigate(residual)
    candidate_json, synth_usage = synthesize_candidate(residual, navigation, model=model)
    outcome = str(candidate_json.get("outcome", "NOT_FOUND_IN_CORPUS"))

    quote = str(candidate_json.get("quote", "") or "")
    if outcome == "FOUND" and not _quote_is_verbatim(quote, navigation.excerpts):
        outcome = "NOT_FOUND_IN_CORPUS"
        candidate_json = {
            **candidate_json,
            "outcome": outcome,
            "rejected_candidate_reason": "candidate quote was not verbatim in retrieved pages",
        }
    if outcome == "FOUND":
        locator = _find_quote_locator(quote, navigation.excerpts)
        if locator is not None:
            candidate_json["locator"] = locator

    total_usage = _merge_usage(navigation.usage, synth_usage)
    return {
        "schema": "caramel.mcu_errata.recall_backstop.v1",
        "created_at": utc_now(),
        "residual": residual,
        "residual_sha256": sha256_text(residual),
        "outcome": outcome,
        "candidate": _candidate_for_output(candidate_json, outcome),
        "provenance": {
            "source": "in_corpus_backstop",
            "proposal_only": True,
            "verification_required": True,
            "pageindex_upstream": PAGEINDEX_UPSTREAM,
            "pageindex_commit": PAGEINDEX_COMMIT,
            "model": model,
            "provider_route": "LiteLLM",
            "corpus_boundary": "exactly demo/mcu_errata/extracted/*.txt",
            "sources": source_meta,
        },
        "navigation_trace": {
            "selections": [selection.__dict__ for selection in navigation.selections],
            "retrieved_pages": [
                {
                    "doc_id": excerpt.doc_id,
                    "doc_name": excerpt.doc_name,
                    "page": excerpt.page,
                    "locator": excerpt.locator,
                    "sha256": sha256_text(excerpt.content),
                }
                for excerpt in navigation.excerpts
            ],
        },
        "raw_candidate_json": candidate_json,
        "usage": total_usage.__dict__,
    }


def _merge_usage(left: Usage, right: Usage) -> Usage:
    costs = [cost for cost in (left.cost_usd, right.cost_usd) if cost is not None]
    return Usage(
        llm_calls=left.llm_calls + right.llm_calls,
        input_tokens=left.input_tokens + right.input_tokens,
        output_tokens=left.output_tokens + right.output_tokens,
        total_tokens=left.total_tokens + right.total_tokens,
        errors=left.errors + right.errors,
        cost_usd=round(sum(costs), 8) if costs else None,
    )


def _candidate_for_output(candidate_json: dict[str, object], outcome: str) -> dict[str, object] | None:
    if outcome != "FOUND":
        return None
    return {
        "candidate_fact": candidate_json.get("candidate_fact"),
        "quote": candidate_json.get("quote"),
        "locator": candidate_json.get("locator"),
        "provenance": "in_corpus_backstop",
        "status": "candidate_unverified",
    }


def main(argv: list[str] | None = None) -> int:
    """CLI entrypoint for one residual run."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("residual")
    parser.add_argument("--out", type=Path, default=None)
    parser.add_argument("--model", default=MODEL)
    args = parser.parse_args(argv)

    result = run_backstop(args.residual, model=args.model)
    out = args.out or RESULT_DIR / f"{slugify(args.residual)}.json"
    write_json(out, result)
    print(json.dumps({"out": str(out.resolve().relative_to(ROOT)), "outcome": result["outcome"]}, indent=2))
    return 0


def slugify(text: str) -> str:
    """Return a short filesystem slug for residual artifacts."""
    slug = re.sub(r"[^a-z0-9]+", "-", text.lower()).strip("-")
    return slug[:80] or "residual"


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
