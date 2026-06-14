# Knowledge: P2-S03 — golden + perf + R-01

Compose P2-S01/S02 + P1 check_excerpt_hashes; only new code is the `compute_dirty(sources_dir=)`
evidence hook (G-13). Golden cases built in-memory. Determinism: sorted. Offline; ASCII.
G-07 uses reciprocal confirmed contradicts edges so both findings dirty. Perf: 1000 synthetic
findings, route+compute_dirty each <1 s, socket monkeypatched.
