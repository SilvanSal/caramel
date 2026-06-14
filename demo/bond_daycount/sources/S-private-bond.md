---
id: S-private-bond
citation: "Private Caramel benchmark: fixed-rate note accrued-interest terms (fictional, synthetic experiment fixture — not investment or legal advice)."
integrity: green
source_format: other
extraction_confidence: high
human_checked: true
---

<!-- passage: convention -->
The instrument's accrued-interest terms specify a 30E/360 day-count on a last-day-of-month basis
(also called 30E/360 ISDA), not Actual/365, not Actual/Actual, and not the basic 30/360 US bond
basis. The accrued-interest day-count fraction is the adjusted day count divided by 360.
<!-- /passage -->

<!-- passage: adjustment -->
Both endpoints are adjusted before counting. Let D1 be the start day-of-month and D2 the end
day-of-month. If D1 is the last calendar day of its month, set D1 = 30. If D2 is the last calendar
day of its month, set D2 = 30. The last day of February (28, or 29 in a leap year) counts as a last
day of month, as does the 31st of a 31-day month; the 30th of a 30-day month is already 30.
<!-- /passage -->

<!-- passage: accrual -->
With the adjusted endpoints, the day count is days = 360*(Y2 - Y1) + 30*(M2 - M1) + (D2 - D1), where
(Y1,M1) and (Y2,M2) are the year and month of the start and end dates. The day-count fraction is
days/360, and the accrued interest is notional * annual_coupon_rate * (days/360).
<!-- /passage -->
