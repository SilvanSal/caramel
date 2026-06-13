"""Tunable validation constants.

Kept separate from validation logic so domain operators can adjust thresholds without
touching the rules that consume them.
"""
from __future__ import annotations

# Minimum number of distinct supporting sources required for `high` confidence.
# Operator-confirmed 2026-06-13 (slice S02): conservative default for hard domains — a single
# clean supporting source may reach `medium`, but `high` requires at least two. Tunable here;
# the derivation logic reads it as an injected default, never a magic literal.
K_HIGH: int = 2
