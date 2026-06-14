"""Tier-1 structural/field validators (S03).

Entailment-and-status structural rules over an already-schema-valid `Finding`:

  - E-01.3: a `verified` evidence finding must carry an `entailment.verdict` on every
    `supported_by[]` entry; a missing one blocks `verified` eligibility.
  - E-02.2: entailment verdicts drive status — any `contradict` implies `disputed`; any
    `partial`/`neutral` (and no `contradict`) implies `draft`; otherwise status is unchanged.

These are pure predicate checks over validated enums — no I/O, no network, no mutation of the
finding or its source file. The required-field cross-field rules (evidence⇒supported_by,
verifiable:false⇒not evidence, assumption⇒risk) are enforced earlier, at schema-construction
time, by `Finding._check_level1_rules` (S01) and are not re-checked here.
"""
from __future__ import annotations

from caramel.model import ClaimRole, EntailmentVerdict, Finding, KindEnum, StatusEnum

MISSING_ENTAILMENT_VERDICT = "missing_entailment_verdict"
STATUS_NOT_JUSTIFIED = "status_not_justified"
INVARIANT_NON_VACUITY_MISSING = "invariant_non_vacuity_missing"
REVIEW_REQUIRED = "review_required"

# Claim roles that must demonstrate non-vacuity (the bound must be able to fail).
_NON_VACUITY_ROLES = (ClaimRole.invariant, ClaimRole.constraint)


def _has_non_vacuity_check(finding: Finding) -> bool:
    """A non_vacuity_check counts only if it carries a result (a bare empty model does not)."""
    return finding.non_vacuity_check is not None and bool(finding.non_vacuity_check.result)


def _has_non_vacuity_rationale(finding: Finding) -> bool:
    """A rationale counts only if it is non-blank."""
    return bool(finding.non_vacuity_rationale and finding.non_vacuity_rationale.strip())


def infer_status(finding: Finding) -> StatusEnum:
    """Return the status *finding* should hold given its entailment verdicts (E-02.2).

    Any `contradict` verdict implies `disputed`; otherwise any `partial`/`neutral` verdict
    implies `draft`; otherwise (all `support`, or no verdicts) the finding's declared status is
    left unchanged. Pure and non-mutating — it reports what the rules require, it does not edit
    the finding or its source file.
    """
    verdicts = [sb.entailment.verdict for sb in finding.supported_by if sb.entailment is not None]
    if any(v == EntailmentVerdict.contradict for v in verdicts):
        return StatusEnum.disputed
    if any(v in (EntailmentVerdict.partial, EntailmentVerdict.neutral) for v in verdicts):
        return StatusEnum.draft
    return finding.status


def check_structural(finding: Finding) -> list[str]:
    """Return structural error strings for *finding* (empty if it is consistent)."""
    errors: list[str] = []

    # E-01.3 — a verified evidence finding needs an entailment.verdict on every source.
    if finding.kind == KindEnum.evidence and finding.status == StatusEnum.verified:
        if any(sb.entailment is None for sb in finding.supported_by):
            errors.append(
                f"{MISSING_ENTAILMENT_VERDICT}: status 'verified' but a supported_by entry of "
                f"{finding.id} has no entailment.verdict - not verified-eligible"
            )

    # E-02.2 — a finding may not declare `verified` if its entailment implies a lesser status.
    if finding.status == StatusEnum.verified:
        inferred = infer_status(finding)
        if inferred != StatusEnum.verified:
            errors.append(
                f"{STATUS_NOT_JUSTIFIED}: declared 'verified' but entailment implies "
                f"'{inferred.value}' for {finding.id}"
            )

    return errors


def check_non_vacuity(finding: Finding) -> list[str]:
    """E-01.7/G-05: an invariant/constraint claim must demonstrate non-vacuity.

    A `claim_role: invariant`/`constraint` finding with neither a `non_vacuity_check` result nor a
    non-blank `non_vacuity_rationale` is rejected with `invariant_non_vacuity_missing` — a bound
    that can never fail is not evidence of anything.
    """
    if finding.claim_role not in _NON_VACUITY_ROLES:
        return []
    if _has_non_vacuity_check(finding) or _has_non_vacuity_rationale(finding):
        return []
    return [
        f"{INVARIANT_NON_VACUITY_MISSING}: {finding.claim_role.value} {finding.id} has no "
        f"non_vacuity_check result and no non_vacuity_rationale"
    ]


def non_vacuity_review(finding: Finding) -> list[str]:
    """E-01.11: a rationale-only invariant passes but is review_required (not mechanical proof)."""
    if finding.claim_role not in _NON_VACUITY_ROLES:
        return []
    if _has_non_vacuity_check(finding):
        return []
    if _has_non_vacuity_rationale(finding):
        return [
            f"{REVIEW_REQUIRED}: {finding.claim_role.value} {finding.id} relies on a "
            f"non_vacuity_rationale only - not mechanically non-vacuous, needs human review"
        ]
    return []
