import math

def onesided_psd(signal, fs):
    N = len(signal)
    if N == 0:
        return []
    
    # Detrend: subtract mean
    mean = sum(signal) / N
    x = [s - mean for s in signal]
    
    # Compute DFT via direct summation (two-sided)
    X = []
    for k in range(N):
        real = 0.0
        imag = 0.0
        for n in range(N):
            angle = 2 * math.pi * k * n / N
            real += x[n] * math.cos(angle)
            imag -= x[n] * math.sin(angle)
        X.append(complex(real, imag))
    
    # Rectangular window: w[n] = 1, U = sum(w[n]^2) = N
    U = N
    
    # Two-sided PSD: |X[k]|^2 / (fs * U)
    psd_two_sided = [ (abs(val)**2) / (fs * U) for val in X ]
    
    # Convert to one-sided
    M = N // 2 + 1
    psd_one_sided = []
    for k in range(M):
        if k == 0 or (N % 2 == 0 and k == N // 2):
            psd_one_sided.append(psd_two_sided[k])
        else:
            psd_one_sided.append(2.0 * psd_two_sided[k])
    
    return psd_one_sided
