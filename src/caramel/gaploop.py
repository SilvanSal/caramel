"""Gap-filling fixpoint loop driver (P5-S03).

Drives the loop from `gap-filling.md §Loop shape`: reload manifest + corpus → gate → route →
emit gap spec → (wait for external resolution) → re-route, to a fixpoint (no open gaps) or a hard
budget cap. Deterministic and **offline**: the driver only reads files, gates, routes, and
re-reads. Resolution rungs are external processes that drop claim/source/manifest files between
iterations — modelled by a single injected `resolver` boundary (default no-op), never an LLM call
from the core.

Two invariants make the loop safe (constitution #3 / `gap-filling.md` "Never weaken this"):
  - **Gate verifies, resolution proposes.** A finding declared `verified` that fails
    `verify_eligibility` is treated as dirty → flagged, never routed → it cannot count as progress,
    so a bad draft cannot spin the loop.
  - **Fixpoint ≠ completeness.** Termination records `fixpoint` ("no new findings emerged"),
    `stalled` (gaps remain but no in-process progress is possible — escalate to ask_expert), or
    `budget_exhausted` (gaps remain when the hard budget cap is hit), never "complete" — coverage
    is unprovable in an open world.
"""
from __future__ import annotations

import json
from collections.abc import Callable
from dataclasses import dataclass, field
from pathlib import Path

from caramel.graph import build_graph
from caramel.model import Finding, StatusEnum
from caramel.packet import gap_spec
from caramel.propagate import compute_dirty, load_sources
from caramel.route import build_corpus_graph, load_corpus, load_manifest, route
from caramel.scope import TaskScope
from caramel.validate import validate

TERMINATION_FIXPOINT = "fixpoint"
TERMINATION_BUDGET_EXHAUSTED = "budget_exhausted"
TERMINATION_STALLED = "stalled"

# The per-iteration external-resolution boundary. Called with the just-finished iteration number;
# an external rung may drop claim/source/manifest files as a side effect. Default is no-op.
Resolver = Callable[[int], None]


@dataclass
class GapLoopResult:
    slice: str
    termination_reason: str
    iterations_run: int
    history: list[dict] = field(default_factory=list)
    unresolved_gaps: list[dict] = field(default_factory=list)

    @property
    def reached_fixpoint(self) -> bool:
        return self.termination_reason == TERMINATION_FIXPOINT


def _gate_blocked(corpus: dict[str, Finding], sources_dir: Path) -> set[str]:
    """Ids of `verified`-status findings that fail Tier-1 validation — proposed, not verified.

    A dropped resolution claim only counts as progress once it is structurally sound: adding every
    `verified`-status finding with a Tier-1 error to the dirty set keeps a bad draft (tampered
    excerpt hash, undecidable confidence, non-vacuous invariant, …) out of the routed sets, so it
    can never spin the loop. Uses the same `validate` gate the rest of the core routes behind.
    """
    blocked: set[str] = set()
    for fid, finding in corpus.items():
        if finding.status == StatusEnum.verified and not validate(
            build_graph(finding), sources_dir
        ).ok:
            blocked.add(fid)
    return blocked


def _corpus_signature(corpus: dict[str, Finding]) -> tuple[tuple[str, str, str], ...]:
    """A stable signature of the corpus content, to detect a between-iteration no-op."""
    return tuple(sorted((fid, f.status.value, f.claim) for fid, f in corpus.items()))


def run_gap_loop(
    findings_dir: Path | str,
    sources_dir: Path | str,
    manifest_path: Path | str,
    *,
    budget: int,
    task_scope: TaskScope | None = None,
    resolver: Resolver | None = None,
) -> GapLoopResult:
    """Run the gap loop over a slice to a fixpoint or the budget cap.

    Reloads the manifest and corpus from disk **every** iteration (state lives in files), so an
    external rung that drops a re-adjudicated manifest + resolving claim between iterations is
    picked up on the next pass. Returns the termination reason, per-iteration history, and any
    unresolved gaps (verbatim, for the ask_expert queue). ``budget`` is the hard cap on iterations.
    """
    if budget < 1:
        raise ValueError(f"budget must be >= 1: {budget}")
    findings_dir = Path(findings_dir)
    sources_dir = Path(sources_dir)
    manifest_path = Path(manifest_path)

    history: list[dict] = []
    unresolved: list[dict] = []
    slice_name = ""
    reason = TERMINATION_BUDGET_EXHAUSTED
    prev_signature: tuple | None = None
    iteration = 0

    while iteration < budget:
        iteration += 1
        manifest = load_manifest(manifest_path)
        slice_name = manifest.slice
        corpus = load_corpus(findings_dir)
        sources = load_sources(sources_dir) if sources_dir.is_dir() else {}
        dirty = compute_dirty(corpus, sources, sources_dir) | _gate_blocked(corpus, sources_dir)
        result = route(build_corpus_graph(corpus), manifest, dirty=dirty, task_scope=task_scope)
        spec = gap_spec(manifest, result)
        gaps = spec["gaps"]
        routable = sorted(result.generative + result.invariant)
        history.append({"iteration": iteration, "routable": routable, "gaps": gaps})

        if not gaps:
            reason = TERMINATION_FIXPOINT
            unresolved = []
            break

        unresolved = gaps
        if iteration >= budget:
            reason = TERMINATION_BUDGET_EXHAUSTED
            break

        signature = (tuple(routable), _corpus_signature(corpus))
        if signature == prev_signature:
            # No change since the previous iteration and gaps remain: budget is left, but no
            # in-process progress is possible, so stop rather than spin it away. Distinct from
            # budget_exhausted (which means the hard cap was actually hit) — a `stalled` run
            # signals the unresolved gaps must escalate to ask_expert.
            reason = TERMINATION_STALLED
            break
        prev_signature = signature

        if resolver is not None:
            resolver(iteration)

    return GapLoopResult(
        slice=slice_name,
        termination_reason=reason,
        iterations_run=iteration,
        history=history,
        unresolved_gaps=unresolved,
    )


def _loop_state_dict(result: GapLoopResult) -> dict:
    return {
        "slice": result.slice,
        "termination": {
            "reason": result.termination_reason,
            "iterations_run": result.iterations_run,
        },
        "history": result.history,
        "unresolved_gaps": result.unresolved_gaps,
    }


def write_loop_state(result: GapLoopResult, path: Path | str) -> None:
    """Write the deterministic, git-versionable loop-state JSON (sorted keys, trailing newline)."""
    text = json.dumps(_loop_state_dict(result), indent=2, sort_keys=True) + "\n"
    Path(path).write_text(text, encoding="utf-8", newline="\n")


def write_ask_expert_queue(result: GapLoopResult, path: Path | str) -> None:
    """Write every unresolved gap's verbatim question to the ask_expert queue (feeds P5-S04)."""
    queue = [
        {
            "kind": gap["kind"],
            "question": gap["question"],
            "resolution_options": gap["resolution_options"],
        }
        for gap in result.unresolved_gaps
    ]
    text = json.dumps({"slice": result.slice, "queue": queue}, indent=2, sort_keys=True) + "\n"
    Path(path).write_text(text, encoding="utf-8", newline="\n")
