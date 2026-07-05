"""P5-S02 — scope-aware routing + packet applicability.

Eval E-P5-02.1 .. .7. A verified finding true in its own scope is quarantined when the task scope
excludes it; a scope-less finding routes exactly as pre-S02 (byte-identity lock).
"""
from __future__ import annotations

import random

from caramel.model import Finding, SliceManifest
from caramel.packet import SCOPE_EXCLUDED_HEADER, render_packet
from caramel.route import build_corpus_graph, route
from caramel.scope import TaskScope, scope_exclusion_reason


def _f(fid: str, *, scope: dict | None = None, valid_from=None, valid_to=None) -> Finding:
    return Finding(
        id=fid,
        type="finding",
        kind="convention",
        claim_role="generative",
        claim=f"claim for {fid}",
        verifiable=True,
        status="verified",
        namespace="build",
        created_at_graph="2026-07-05",
        scope=scope,
        valid_from=valid_from,
        valid_to=valid_to,
    )


def _corpus(*findings: Finding) -> dict[str, Finding]:
    return {f.id: f for f in findings}


REV_A = _f("F-revA", scope={"device_family": "SAM E70", "silicon_revisions": ["A"]})
REV_B = _f("F-revB", scope={"device_family": "SAM E70", "silicon_revisions": ["B"]})
REV_ALL = _f("F-all", scope={"device_family": "SAM E70", "silicon_revisions": ["all"]})
NO_SCOPE = _f("F-noscope")
SCOPE_CORPUS = _corpus(REV_A, REV_B, REV_ALL, NO_SCOPE)
SEEDS = SliceManifest(slice="t", seeds=["F-revA", "F-revB", "F-all", "F-noscope"])
TASK_B = TaskScope(device_family="SAM E70", silicon_revision="B")


def _routed(corpus, manifest, task_scope=None):
    return route(build_corpus_graph(corpus), manifest, task_scope=task_scope)


# --- E-P5-02.1 / .2 revision routing ------------------------------------------


def test_rev_a_finding_excluded_under_rev_b_task() -> None:
    result = _routed(SCOPE_CORPUS, SEEDS, TASK_B)
    assert result.scope_excluded == ["F-revA"]
    assert "silicon_revisions ['A']" in result.scope_reasons["F-revA"]
    assert "rev 'B'" in result.scope_reasons["F-revA"]


def test_rev_b_and_all_and_undated_route_under_rev_b_task() -> None:
    result = _routed(SCOPE_CORPUS, SEEDS, TASK_B)
    assert set(result.generative) == {"F-revB", "F-all", "F-noscope"}
    assert "F-revA" not in result.generative


# --- E-P5-02.3 temporal validity ----------------------------------------------


def test_temporal_validity_excludes_out_of_window() -> None:
    corpus = _corpus(
        _f("F-future", valid_from="2027-01-01"),
        _f("F-expired", valid_to="2026-01-01"),
        _f("F-current", valid_from="2026-01-01", valid_to="2027-01-01"),
    )
    manifest = SliceManifest(slice="t", seeds=["F-future", "F-expired", "F-current"])
    result = _routed(corpus, manifest, TaskScope(as_of="2026-06-01"))
    assert set(result.scope_excluded) == {"F-future", "F-expired"}
    assert result.generative == ["F-current"]


def test_valid_to_is_exclusive_at_boundary() -> None:
    corpus = _corpus(_f("F-x", valid_from="2026-01-01", valid_to="2026-06-01"))
    manifest = SliceManifest(slice="t", seeds=["F-x"])
    # as-of == valid_to ⇒ expired (window is [from, to))
    assert _routed(corpus, manifest, TaskScope(as_of="2026-06-01")).scope_excluded == ["F-x"]
    assert _routed(corpus, manifest, TaskScope(as_of="2026-05-31")).generative == ["F-x"]


# --- E-P5-02.4 device family --------------------------------------------------


def test_device_family_mismatch_excluded() -> None:
    corpus = _corpus(_f("F-stm", scope={"device_family": "STM32H7"}))
    manifest = SliceManifest(slice="t", seeds=["F-stm"])
    result = _routed(corpus, manifest, TaskScope(device_family="SAM E70"))
    assert result.scope_excluded == ["F-stm"]
    assert "device_family" in result.scope_reasons["F-stm"]


def test_scopeless_finding_never_excluded() -> None:
    # A finding with neither scope nor validity makes no applicability claim.
    assert scope_exclusion_reason(NO_SCOPE, TASK_B) is None


# --- E-P5-02.5 byte-identity regression lock ----------------------------------


def test_no_task_scope_is_byte_identical_to_pre_s02() -> None:
    # Rendering with an empty/None task scope must not perturb the packet at all.
    without = render_packet(SCOPE_CORPUS, SEEDS, _routed(SCOPE_CORPUS, SEEDS))
    with_none = render_packet(
        SCOPE_CORPUS, SEEDS, _routed(SCOPE_CORPUS, SEEDS, TaskScope())
    )
    assert without == with_none
    # No OUT-OF-SCOPE section, no applies lines when no scope is applied.
    assert SCOPE_EXCLUDED_HEADER not in without
    assert "  applies:" not in without


def test_noscope_corpus_byte_identical_even_with_task_scope() -> None:
    # A corpus whose findings declare no scope renders identically with or without a task scope.
    corpus = _corpus(_f("F-a"), _f("F-b"))
    manifest = SliceManifest(slice="t", seeds=["F-a", "F-b"])
    baseline = render_packet(corpus, manifest, _routed(corpus, manifest))
    scoped = render_packet(corpus, manifest, _routed(corpus, manifest, TASK_B))
    assert baseline == scoped


# --- E-P5-02.6 packet rendering -----------------------------------------------


def test_packet_renders_out_of_scope_section_and_applicability() -> None:
    result = _routed(SCOPE_CORPUS, SEEDS, TASK_B)
    text = render_packet(SCOPE_CORPUS, SEEDS, result)
    assert SCOPE_EXCLUDED_HEADER in text
    assert "- F-revA" in text.split(SCOPE_EXCLUDED_HEADER)[1]
    assert "scope reason: scope silicon_revisions ['A']" in text
    # in-scope claims that carry a scope get an applicability line
    assert "applies: device_family='SAM E70', silicon_revisions=['B']" in text
    # the scope-less claim gets no applies line
    bind = text.split(SCOPE_EXCLUDED_HEADER)[0]
    assert "F-noscope" in bind


# --- E-P5-02.7 determinism ----------------------------------------------------


def test_scope_routing_deterministic() -> None:
    baseline = _routed(SCOPE_CORPUS, SEEDS, TASK_B)
    for _ in range(10):
        items = list(SCOPE_CORPUS.items())
        random.shuffle(items)
        r = _routed(dict(items), SEEDS, TASK_B)
        assert r.scope_excluded == baseline.scope_excluded
        assert r.generative == baseline.generative
        assert r.scope_reasons == baseline.scope_reasons
    text1 = render_packet(SCOPE_CORPUS, SEEDS, baseline)
    text2 = render_packet(SCOPE_CORPUS, SEEDS, _routed(SCOPE_CORPUS, SEEDS, TASK_B))
    assert text1 == text2
