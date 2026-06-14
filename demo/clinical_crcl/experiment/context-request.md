# Clean Context Request To Caramel

Route the verified context needed to implement the Meridian creatinine-clearance task in
`demo/clinical_crcl/experiment/task.md`.

Target symbol:

```text
meridian_crcl
```

Domain:

```text
Cockcroft-Gault creatinine clearance / institutional renal dosing protocol
```

Use the Meridian CrCl experiment slice manifest:

```text
demo/clinical_crcl/manifests/crcl-slice.md
```

Do not add equations, weight-selection rules, thresholds, creatinine handling, caps, or expected
outputs to this request. Those must come only from Caramel's routed findings.
