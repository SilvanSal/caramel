# Phase-0 Meridian creatinine-clearance task

Implement, in Python, a single function:

    def meridian_crcl(age, height_in, weight_kg, scr_mg_dl, is_female):

returning the Meridian Health System adult renal-dosing creatinine clearance (in mL/min) for one
patient, as a float.

Inputs:

- `age` — age in years (float).
- `height_in` — height in inches (float).
- `weight_kg` — total body weight in kilograms (float).
- `scr_mg_dl` — serum creatinine in mg/dL (float).
- `is_female` — `True` for a female patient, `False` for a male patient.

Use only Python's standard library. Return a single float.
