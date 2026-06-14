import math

def onesided_psd(signal, fs):
    N = len(signal)
    if N == 0:
        return []
    
    # Subtract the mean (constant detrend)
    mean = sum(signal) / N
    x = [v - mean for v in signal]
    
    # Compute the DFT (naive O(N^2) implementation for arbitrary N)
    X = []
    for k in range(N):
        re = 0.0
        im = 0.0
        for n in range(N):
            angle = 2.0 * math.pi * k * n / N
            re += x[n] * math.cos(angle)
            im -= x[n] * math.sin(angle)
        X.append((re, im))
    
    # Rectangular window power U = sum(w[n]^2) = N
    U = N
    
    # Build one-sided PSD
    # Number of bins = N//2 + 1
    psd = []
    for k in range(N // 2 + 1):
        re, im = X[k]
        power = re * re + im * im
        density = power / (fs * U)
        
        # Double for one-sided conversion, except DC and Nyquist
        if k == 0 or (N % 2 == 0 and k == N // 2):
            pass  # no doubling
        else:
            density *= 2.0
        
        psd.append(density)
    
    return psd
