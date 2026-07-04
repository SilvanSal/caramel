---
slice: gaalas_21_v3_E
seeds:
  - F-ga21-005
  - F-ga21-006
  - F-ga21-018
  - F-ga21-042
  - F-ga21-047
bindings:
  - id: F-ga21-047
    binding: applies
    reason: "Task-tailored procedure stating the exact assembly of the target quantity; its stated regime (direct gap, hole bands degenerate at the band edge) matches the task."
    proposed_by: experimenter/oracle-informed
  - id: F-ga21-005
    binding: applies
    reason: "The task's target quantity is a relative effective mass for a direct band-to-band transition; the electron-hole pair-reduction rule this claim states is in scope for that transition."
    proposed_by: experimenter/oracle-informed
  - id: F-ga21-018
    binding: applies
    reason: "The task's valence band has heavy- and light-hole bands degenerate at the band edge; the degenerate-band density-of-states combination rule this claim states is in scope for the target quantity."
    proposed_by: experimenter/oracle-informed
  - id: F-ga21-006
    binding: adjacent
    reason: "Gives the optical joint DOS spectrum rho(nu), a different quantity from the unitless relative effective mass this task computes; its scope is the spectrum, not the mass."
    proposed_by: experimenter/oracle-informed
  - id: F-ga21-042
    binding: adjacent
    reason: "Concerns the ratio of quasi-Fermi energy parameters at transparency, not the effective-mass computation this task performs."
    proposed_by: experimenter/oracle-informed
coverage: complete
coverage_note: "The procedure claim pins the assembly of the target quantity; together with its cited ingredient claims the implementation is uniquely determined."
affected_node_types:
  - finding
---
Arm E: arm D's right-way bindings plus the task-tailored procedure claim F-ga21-047
(oracle-informed expert authorship - measures pipeline delivery of existing expert knowledge,
not knowledge discovery). Coverage complete: the procedure supplies the assembly rule whose
absence produced the v1/v2 nulls.
