import math

def onesided_psd(signal, fs):
    N = len(signal)
    # Detrend: subtract mean
    mean = sum(signal) / N
    x = [s - mean for s in signal]
    
    # Compute DFT directly
    X = []
    for k in range(N):
        real_part = 0.0
        imag_part = 0.0
        for n in range(N):
            angle = -2.0 * math.pi * k * n / N
            real_part += x[n] * math.cos(angle)
            imag_part += x[n] * math.sin(angle)
        X.append(complex(real_part, imag_part))
    
    # Squared magnitude
    mag2 = [abs(val)**2 for val in X]
    
    # Window power U = sum(w[n]^2) for rectangular window w[n]=1 -> U = N
    U = float(N)
    
    # Density normalization: divide by (fs * U)
    psd_two_sided = [m / (fs * U) for m in mag2]
    
    # One-sided folding
    half = N // 2
    onesided = []
    # DC bin (k=0)
    onesided.append(psd_two_sided[0])
    # Positive frequencies
    for k in range(1, half + 1):
        val = 2.0 * psd_two_sided[k]
        onesided.append(val)
    # If N is even, Nyquist bin (k=N/2) is already handled by loop, but we must undo doubling
    if N % 2 == 0:
        onesided[-1] = psd_two_sided[half]  # Nyquist not doubled
    
    return onesided
