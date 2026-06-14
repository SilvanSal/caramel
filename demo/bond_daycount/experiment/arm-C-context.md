# Arm C - routed atomic findings (cite-or-flag packet)

(Give the agent task.md + the verified claims below. Each is source-cited.)

## Verified domain claims for this slice

- [invariant] Accrued interest = notional * annual_coupon_rate * (days/360), with days from the 30E/360 ISDA day-count.  (cite: S-private-bond#accrual)
- [constraint] The note's accrued interest uses a 30E/360 last-day-of-month day-count (30E/360 ISDA), not Actual/365, Actual/Actual, or basic 30/360 US.  (cite: S-private-bond#convention)
- [invariant] 30E/360 ISDA start-date rule: if the start day D1 is the last calendar day of its month, set D1 = 30 (incl. last day of February and the 31st).  (cite: S-private-bond#adjustment)
- [invariant] 30E/360 ISDA end-date rule: if the end day D2 is the last calendar day of its month, set D2 = 30 (incl. last day of February and the 31st).  (cite: S-private-bond#adjustment)
- [invariant] 30E/360 day count is days = 360*(Y2 - Y1) + 30*(M2 - M1) + (D2 - D1) using the adjusted endpoints; fraction = days/360.  (cite: S-private-bond#accrual)
