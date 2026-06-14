import math

def onesided_psd(signal, fs):
    """
    One-sided power spectral density estimate using the standard periodogram convention:
    rectangular window, constant detrending, density scaling (dividing by fs * U with U = N),
    and proper one-sided folding (doubling except DC and Nyquist bins).
    """
    N = len(signal)
    if N == 0:
        return []
    # Detrend: remove mean
    mean_val = sum(signal) / N
    x = [val - mean_val for val in signal]

    # Compute DFT using direct O(N^2) algorithm (since we cannot use numpy)
    # X[k] = sum_{n=0}^{N-1} x[n] * exp(-2j*pi*k*n / N)
    X = []
    for k in range(N // 2 + 1):
        real_part = 0.0
        imag_part = 0.0
        for n, xn in enumerate(x):
            angle = -2.0 * math.pi * k * n / N
            real_part += xn * math.cos(angle)
            imag_part += xn * math.sin(angle)
        X.append(complex(real_part, imag_part))

    # Rectangular window: w[n] = 1, so U = sum(w^2) = N
    U = float(N)

    # Density normalization: |X|^2 / (fs * U), but for one-sided we will double later
    psd_two_sided = []
    for val in X:
        mag2 = val.real**2 + val.imag**2
        psd_two_sided.append(mag2 / (fs * U))

    # Convert to one-sided: double all bins except DC (k=0) and Nyquist (k=N/2 when N even)
    onesided = []
    for k in range(len(psd_two_sided)):
        val = psd_two_sided[k]
        if k == 0:
            onesided.append(val)
        elif N % 2 == 0 and k == N // 2:
            onesided.append(val)
        else:
            onesided.append(2.0 * val)

    return onesided
