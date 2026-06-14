import math

def onesided_psd(signal, fs):
    N = len(signal)
    if N == 0:
        return []
    
    # detrend by subtracting mean
    mean = sum(signal) / N
    x = [s - mean for s in signal]
    
    # compute DFT directly for k = 0 .. floor(N/2)
    out_len = N // 2 + 1
    psd = []
    
    for k in range(out_len):
        real_part = 0.0
        imag_part = 0.0
        for n in range(N):
            angle = 2 * math.pi * k * n / N
            real_part += x[n] * math.cos(angle)
            imag_part -= x[n] * math.sin(angle)
        mag2 = real_part * real_part + imag_part * imag_part
        
        # density normalization: fs * U, where U = N for rectangular window
        density = mag2 / (fs * N)
        
        # one-sided scaling: multiply by 2 except DC and Nyquist
        if k == 0:
            pass
        elif k == N - k:  # Nyquist bin when N is even; N-k == k implies k == N/2
            pass
        else:
            density *= 2.0
        
        psd.append(density)
    
    return psd
