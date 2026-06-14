import math

def onesided_psd(signal, fs):
    """
    Compute one-sided power spectral density via the reference periodogram method.
    
    Parameters
    ----------
    signal : list of float
        Real-valued time series.
    fs : float
        Sampling frequency in Hz.
    
    Returns
    -------
    list of float
        One-sided PSD values, length = len(signal)//2 + 1.
    """
    N = len(signal)
    if N == 0:
        return []
    
    # 1. Detrend: remove constant offset (sample mean)
    mean = sum(signal) / N
    x = [s - mean for s in signal]
    
    # 2. Rectangular window: w[n] = 1, so window power U = sum(w^2) = N
    U = float(N)
    
    # 3. Compute DFT via direct O(N^2) summation
    X_real = []
    X_imag = []
    for k in range(N):
        re = 0.0
        im = 0.0
        for n in range(N):
            angle = 2.0 * math.pi * k * n / N
            re += x[n] * math.cos(angle)
            im -= x[n] * math.sin(angle)
        X_real.append(re)
        X_imag.append(im)
    
    # 4. Compute two-sided density: |X[k]|^2 / (fs * U)
    two_sided = []
    for k in range(N):
        mag2 = X_real[k]**2 + X_imag[k]**2
        two_sided.append(mag2 / (fs * U))
    
    # 5. Fold to one-sided, doubling all bins except DC and (when N even) Nyquist
    half = N // 2 + 1
    result = []
    for k in range(half):
        if k == 0:
            result.append(two_sided[0])  # DC bin, no doubling
        elif (N % 2 == 0) and (k == N // 2):
            result.append(two_sided[k])  # Nyquist bin, no doubling
        else:
            result.append(2.0 * two_sided[k])
    
    return result
