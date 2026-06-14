# Arm B1 - sanitized prose briefing

(Give the agent task.md + the briefing below.)

## Background briefing

MEELS-like loss conversions commonly turn a complex retarded response into a non-negative loss
intensity by using the sign of the imaginary response. The exact observable depends on the local
benchmark convention: it may include a damping factor, a low-momentum regularizer, and a fixed
calibration prefactor.

Be careful not to substitute a generic dielectric-loss formula or normalize the output unless the
task explicitly asks for that. For this benchmark, the function should return raw per-sample loss
values with negative roundoff clipped to zero.
