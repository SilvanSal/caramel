# Phase-0 private bond accrued-interest task

Implement, in Python, a single function:

    def accrued_interest(notional, annual_coupon_rate, start_iso, end_iso):

returning the accrued interest on a fixed-rate note for the Caramel private benchmark instrument,
as a float.

Inputs:

- `notional` — face/notional amount (float).
- `annual_coupon_rate` — annual coupon rate as a decimal, e.g. `0.05` for 5% (float).
- `start_iso` — accrual start date as an ISO string `"YYYY-MM-DD"`.
- `end_iso` — accrual end date as an ISO string `"YYYY-MM-DD"`.

Use only Python's standard library. Return a single float (the accrued interest).
