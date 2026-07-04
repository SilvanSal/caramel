---
slice: gaalas_21_v3_D
seeds:
  - F-ga21-005
  - F-ga21-006
  - F-ga21-018
  - F-ga21-042
bindings:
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
coverage: incomplete
coverage_note: "The binding claims supply two ingredient rules, but no claim states how they compose into the final unitless relative effective mass for this task; the composition rule (which quantities combine, and how) is absent from every source."
affected_node_types:
  - finding
---
Right-way binding pass (arm D): adjudicated by the experimenter with oracle knowledge of the
task, per the production design (selector proposes, human reviews). Label: mechanism test of
the quarantine under a CORRECT adjudication - not a selector validation. Seeds identical to
v2 slice.md; reasons state scope fit only and deliberately do not reveal the missing assembly
rule.
