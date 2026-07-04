# SAME70 qualification reference traces

These sources are minimal bare-metal programs for `harness/run_trace.py`. They are
register-level reference programs transcribed from the pinned Microchip CMSIS/ASF register
definitions and the DS80000767J workaround text. The full ASF driver stack is not linked in
this stub harness because the qualification oracle needs only the visible register-write
sequence, not ASF board startup.

For each task, `Tn-hal.c` is the workaround-aware reference and `Tn-naive.c` is the
datasheet-style near miss used by the non-vacuity tests.
