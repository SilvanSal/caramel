"""Task-scope applicability — mechanical quarantine of out-of-scope findings (P5-S02).

A verified finding can be true in its own scope yet wrong for the task at hand: a rev-A register
layout must not be routed into a rev-B build. `scope_exclusion_reason` decides, deterministically
and offline, whether a finding's declared `scope`/validity excludes a given task, returning a
rendered reason so the quarantine is never silent. Pure over its inputs — no I/O, no network.

A finding that declares no `scope` and no validity makes no applicability claim and is therefore
never excluded here (excluding it would be silent over-restriction); such findings route exactly
as they did before this slice.
"""
from __future__ import annotations

from dataclasses import dataclass

from caramel.model import Finding


@dataclass(frozen=True)
class TaskScope:
    """The applicability envelope of a task a slice is being routed for.

    All axes optional: only the ones set constrain routing. An all-empty scope excludes nothing
    (routing behaves as pre-S02). `as_of` is an ISO `YYYY-MM-DD` date.
    """

    device_family: str | None = None
    silicon_revision: str | None = None
    as_of: str | None = None

    def is_empty(self) -> bool:
        return not (self.device_family or self.silicon_revision or self.as_of)


def _norm(value: str) -> str:
    return value.strip().casefold()


def scope_exclusion_reason(finding: Finding, task: TaskScope) -> str | None:
    """Return why *finding* is out of scope for *task*, or ``None`` if it applies.

    First-match-wins over device family, silicon revision, then temporal validity. Deterministic;
    an empty task scope or a scope-less/validity-less finding always returns ``None``.
    """
    if task.is_empty():
        return None

    scope = finding.scope
    if (
        task.device_family
        and scope is not None
        and scope.device_family
        and _norm(scope.device_family) != _norm(task.device_family)
    ):
        return (
            f"scope device_family '{scope.device_family}' != task device_family "
            f"'{task.device_family}'"
        )

    if (
        task.silicon_revision
        and scope is not None
        and scope.silicon_revisions
        and "all" not in scope.silicon_revisions
        and task.silicon_revision not in scope.silicon_revisions
    ):
        return (
            f"scope silicon_revisions {scope.silicon_revisions}; task targets rev "
            f"'{task.silicon_revision}'"
        )

    if task.as_of:
        if finding.valid_from and task.as_of < finding.valid_from:
            return f"valid_from {finding.valid_from} is after as-of date {task.as_of}"
        if finding.valid_to and task.as_of >= finding.valid_to:
            return f"valid_to {finding.valid_to} is on/before as-of date {task.as_of}"

    return None
