import math
import cmath

def onesided_psd(signal, fs):
    N = len(signal)
    if N == 0:
        return []
    
    # 1. Subtract the sample mean (constant detrend)
    mean_val = sum(signal) / N
    detrended = [x - mean_val for x in signal]
    
    # 2. Compute DFT
    dft = []
    for k in range(N):
        sum_k = 0j
        for n in range(N):
            angle = 2 * math.pi * k * n / N
            sum_k += detrended[n] * complex(math.cos(angle), -math.sin(angle))
        dft.append(sum_k)
    
    # 3. Two-sided squared magnitude
    # Boxcar window: w[n] = 1, U = sum(w^2) = N
    U = N
    # Power spectral density (two-sided): |X|^2 / (fs * U)
    psd_two_sided = [(abs(Xk)**2) / (fs * U) for Xk in dft]
    
    # 4. One-sided output: bins 0 .. floor(N/2)
    output_len = N // 2 + 1
    one_sided = []
    for k in range(output_len):
        val = psd_two_sided[k]
        # Double except DC (k=0) and Nyquist (k=N/2 when N even)
        if k == 0:
            pass
        elif k == N // 2 and N % 2 == 0:
            pass
        else:
            val *= 2.0
        one_sided.append(val)
    
    return one_sided
