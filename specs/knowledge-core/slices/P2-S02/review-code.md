# Code Review — P2-S02

_Code-Reviewer · 2026-06-14 · max (adversarial)_

**PASS** (2 advisory). 
- `compute_dirty` fixpoint terminates (only-add, finite) and is transitively correct: retraction
  roots (disputed/superseded, red-source-supported, confirmed-contradiction) propagate dirty over
  `derived_from`. E-05.1/.2/.3/.6 green. ✅
- `detect_cycles` (nx.simple_cycles over derived_from+supersedes) catches self-loops and multi-node
  cycles; deterministic (sorted cycles + sorted list). ✅
- `check_synthesis_floor` enforces confidence(synthesis) ≤ min(parents) with an explicit ordering
  (contested<low<medium<high); skips parents without confidence. ✅
- `route(dirty=)` excludes dirtied findings to flagged (E-05.6 integration test). ✅

**Advisory 1:** E-05.3 marks the finding *declaring* the confirmed `contradicts` edge dirty; the
counterpart finding (the edge target) is not auto-dirtied unless it has its own edge. The S06 gate
already blocks the declaring finding; reciprocal blocking is a possible refinement (P3/later), not
required by the eval.
**Advisory 2:** `compute_dirty` is O(n²) worst-case (fixpoint × scan). Fine at the P2-S03 <1 s/1000
budget; revisit with a worklist (queue dependents of newly-dirtied nodes) if a deep corpus stresses it.
