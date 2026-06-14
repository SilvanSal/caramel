import math

def onesided_psd(signal, fs):
    # Remove constant offset
    mean_val = sum(signal) / len(signal)
    detrended = [x - mean_val for x in signal]
    
    N = len(detrended)
    
    # Compute DFT using direct summation (rectangular window)
    X_re = [0.0] * N
    X_im = [0.0] * N
    
    for k in range(N):
        sum_re = 0.0
        sum_im = 0.0
        for n in range(N):
            angle = 2.0 * math.pi * k * n / N
            sum_re += detrended[n] * math.cos(angle)
            sum_im -= detrended[n] * math.sin(angle)
        X_re[k] = sum_re
        X_im[k] = sum_im
    
    # Window power U for rectangular window: sum of w[n]^2 = N
    U = float(N)
    
    # Compute one-sided PSD
    output_len = N // 2 + 1
    psd = [0.0] * output_len
    
    for k in range(output_len):
        mag_sq = X_re[k]**2 + X_im[k]**2
        density = mag_sq / (fs * U)
        
        if k == 0:
            factor = 1.0
        elif N % 2 == 0 and k == N // 2:
            factor = 1.0
        else:
            factor = 2.0
            
        psd[k] = factor * density
    
    return psd
