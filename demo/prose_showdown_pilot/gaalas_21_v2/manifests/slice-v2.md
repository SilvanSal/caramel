---
slice: gaalas_21_v2
seeds:
  - F-ga21-005
  - F-ga21-006
  - F-ga21-018
  - F-ga21-042
bindings:
  - id: F-ga21-042
    binding: adjacent
    reason: "The claim concerns the ratio of Fermi-energy parameters at transparency, which is not the quantity this task computes; this task computes a relative effective mass for the DOS."
    proposed_by: deepseek-v4-pro/SELECT-PROMPT
  - id: F-ga21-005
    binding: adjacent
    reason: "The claim defines a reduced effective mass for direct band-to-band transitions (optical joint density of states), but this task defines a different quantity: the density-of-states relative effective mass combining electron and hole DOS masses."
    proposed_by: deepseek-v4-pro/SELECT-PROMPT
  - id: F-ga21-006
    binding: adjacent
    reason: "The claim gives the combined optical DOS per unit volume using m_r, which is not the unitless relative effective mass this task computes."
    proposed_by: deepseek-v4-pro/SELECT-PROMPT
  - id: F-ga21-018
    binding: applies
    reason: "The claim defines the density-of-states effective mass for two degenerate hole bands using m_hh and m_lh, which directly matches one component the task needs to combine with m_e to compute the relative DOS effective mass."
    proposed_by: deepseek-v4-pro/SELECT-PROMPT
coverage: incomplete
coverage_note: "No claim defines how to combine m_e and m_h into the final unitless relative effective mass m_r; the task requires a rule (e.g., sum, ratio, or product) that is not provided."
affected_node_types:
  - finding
---
Bindings + coverage proposed one-shot by the frozen SELECT-PROMPT pass over the BARE task
and the flat routed claim list; converted deterministically (unknown ids dropped, never
hand-fixed). Seeds identical to slice.md.
