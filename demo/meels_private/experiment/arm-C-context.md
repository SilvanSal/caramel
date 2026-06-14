# Arm C - routed atomic findings (cite-or-flag packet)

(Give the agent task.md + the verified claims below. Each is source-cited.)

## Verified domain claims for this slice

- [constraint] Private MEELS benchmark clips negative post-conversion values to zero.  (cite: S-private-meels#clipping)
- [invariant] Private MEELS benchmark damping factor is exp(-q/2.5).  (cite: S-private-meels#conversion)
- [invariant] Private MEELS benchmark denominator is q^2+0.17^2.  (cite: S-private-meels#conversion)
- [invariant] Private MEELS benchmark uses -Im chi as the loss numerator.  (cite: S-private-meels#conversion)
- [constraint] Private MEELS benchmark does not normalize or rescale positive loss values.  (cite: S-private-meels#clipping)
- [invariant] Private MEELS benchmark calibration prefactor C equals 7.31.  (cite: S-private-meels#conversion)
