---
id: S-meridian-crcl
citation: "Meridian Health System adult renal dosing protocol, internal pharmacy manual v3 (fictional, synthetic experiment fixture — not medical guidance)."
integrity: green
source_format: other
extraction_confidence: high
human_checked: true
---

<!-- passage: formula -->
The Meridian adult renal dosing protocol estimates creatinine clearance with the Cockcroft-Gault
equation, not an eGFR equation: CrCl_mL_min = (140 - age_years) * dosing_weight_kg * sex_factor /
(72 * serum_creatinine_mg_dL), where sex_factor is 0.85 for female patients and 1.0 for male
patients. The reported clearance is capped at 120 mL/min; any computed value above 120 is reported
as 120.
<!-- /passage -->

<!-- passage: weight -->
Ideal body weight uses the Devine formula in kilograms: 50 + 2.3*(height_inches - 60) for male
patients and 45.5 + 2.3*(height_inches - 60) for female patients. The dosing weight fed into
Cockcroft-Gault is selected by a three-way rule: if total body weight is below ideal body weight,
use total body weight; if total body weight exceeds 1.25 times ideal body weight, use adjusted body
weight = ideal + 0.4*(total - ideal); otherwise use ideal body weight.
<!-- /passage -->

<!-- passage: creatinine -->
Serum creatinine is floored at 0.8 mg/dL for this protocol: any serum creatinine below 0.8 is raised
to 0.8 before the Cockcroft-Gault calculation, to avoid overestimating clearance in low-muscle-mass
patients.
<!-- /passage -->
