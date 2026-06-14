# Arm C - routed atomic findings (cite-or-flag packet)

(Give the agent task.md + the verified claims below. Each is source-cited.)

## Verified domain claims for this slice

- [constraint] Meridian reported CrCl is capped at 120 mL/min; any computed value above 120 is reported as 120.  (cite: S-meridian-crcl#formula)
- [invariant] Meridian renal dosing uses Cockcroft-Gault CrCl = (140 - age) * dosing_weight_kg * sex_factor / (72 * SCr_mg_dL), not an eGFR equation.  (cite: S-meridian-crcl#formula)
- [invariant] Meridian ideal body weight uses Devine in kg: 50 + 2.3*(height_in - 60) for male, 45.5 + 2.3*(height_in - 60) for female.  (cite: S-meridian-crcl#weight)
- [invariant] Meridian floors serum creatinine at 0.8 mg/dL: any SCr below 0.8 is raised to 0.8 before the Cockcroft-Gault calculation.  (cite: S-meridian-crcl#creatinine)
- [invariant] Meridian Cockcroft-Gault sex_factor is 0.85 for female patients and 1.0 for male patients.  (cite: S-meridian-crcl#formula)
- [constraint] Meridian dosing weight: if TBW < IBW use TBW; if TBW > 1.25*IBW use adjusted = IBW + 0.4*(TBW - IBW); otherwise use IBW.  (cite: S-meridian-crcl#weight)
