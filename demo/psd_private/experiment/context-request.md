# Clean Context Request To Caramel

Route the verified context needed to implement the Helios PSD task in
`demo/psd_private/experiment/task.md`.

Target symbol:

```text
private_psd
```

Domain:

```text
windowed one-sided power spectral density / spectral benchmark calibration
```

Use the Helios PSD experiment slice manifest:

```text
demo/psd_private/manifests/psd-slice.md
```

Do not add window formulas, normalization factors, one-sided rules, density scaling, calibration
gains, or expected outputs to this request. Those must come only from Caramel's routed findings.
