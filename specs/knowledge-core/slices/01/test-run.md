# Test Run — Slice S01

_Generated: 2026-06-13_

## Command

```
uv run pytest -v --tb=short
```

## Results

| Metric | Value |
|---|---|
| Passed | 16 |
| Failed | 0 |
| Skipped | 0 |
| Errors | 0 |
| Duration | ~0.23s |

## Final commit SHA

`cffd3b1ae0d0ae7bd2d33408c863c41085094e18`

## Skipped tests

None.

## Test list (all passed)

```
tests/test_model.py::TestOntologyCapsRejectUnknownTypes::test_ontology_caps_reject_unknown_types PASSED
tests/test_model.py::TestFindingSchemaRoundTrip::test_finding_schema_round_trip PASSED
tests/test_model.py::TestRequiredFieldsMissingRaises::test_required_fields_missing_raises PASSED
tests/test_model.py::TestOptionalFieldsAbsentIsValid::test_optional_fields_absent_is_valid PASSED
tests/test_model.py::TestEvidenceKindRequiresNonemptySupportedBy::test_evidence_kind_requires_nonempty_supported_by PASSED
tests/test_model.py::TestSynthesisKindRequiresNonemptyDerivedFrom::test_synthesis_kind_requires_nonempty_derived_from PASSED
tests/test_model.py::TestDecisionKindRequiresDecisionRef::test_decision_kind_requires_decision_ref PASSED
tests/test_model.py::TestAssumptionTypeRequiresRiskAndNoEvidence::test_assumption_type_requires_risk_and_no_evidence PASSED
tests/test_model.py::TestVerifiableFalseCannotBeEvidence::test_verifiable_false_cannot_be_evidence PASSED
tests/test_model.py::TestConfidenceFieldTypedAsEnum::test_confidence_field_typed_as_enum PASSED
tests/test_model.py::TestConfidenceFieldTypedAsEnum::test_confidence_accepts_all_valid_values PASSED
tests/test_model.py::TestSourceModelRoundTrip::test_source_model_round_trip PASSED
tests/test_model.py::TestSourceModelRoundTrip::test_source_integrity_enum_rejection PASSED
tests/test_parse.py::TestFrontmatterToFindingParsesValidYaml::test_frontmatter_to_finding_parses_valid_yaml PASSED
tests/test_parse.py::TestFrontmatterToFindingParsesValidYaml::test_frontmatter_unknown_enum_raises PASSED
tests/test_parse.py::TestFrontmatterToFindingParsesValidYaml::test_frontmatter_missing_required_field_raises PASSED
```
