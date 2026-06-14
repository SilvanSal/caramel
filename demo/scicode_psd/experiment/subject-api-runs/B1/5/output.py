import math
import cmath

def onesided_psd(signal, fs):
    """
    One-sided power spectral density estimate using the reference periodogram convention.
    
    Parameters:
        signal: list of real floats (sampled uniformly)
        fs: sampling frequency in Hz (float)
    
    Returns:
        list of floats of length len(signal) // 2 + 1
    """
    N = len(signal)
    if N == 0:
        return []
    
    # Step 1: Remove constant offset (detrend by subtracting mean)
    mean = sum(signal) / N
    detrended = [x - mean for x in signal]
    
    # Step 2: Apply rectangular window (w[n] = 1 for all n) and compute window power U
    # For boxcar window, U = sum_n w[n]^2 = N
    U = N
    
    # Step 3: Compute DFT of detrended signal
    # X[k] = sum_{n=0}^{N-1} x[n] * exp(-2*pi*i*k*n/N)
    X = []
    for k in range(N):
        real_part = 0.0
        imag_part = 0.0
        for n in range(N):
            angle = -2.0 * math.pi * k * n / N
            real_part += detrended[n] * math.cos(angle)
            imag_part += detrended[n] * math.sin(angle)
        X.append(complex(real_part, imag_part))
    
    # Step 4: Compute two-sided PSD: |X[k]|^2 / (fs * U)
    two_sided = []
    for k in range(N):
        psd_val = (X[k].real**2 + X[k].imag**2) / (fs * U)
        two_sided.append(psd_val)
    
    # Step 5: Compute one-sided PSD
    # For N even:
    #   DC bin (k=0): leave as is
    #   Nyquist bin (k=N/2): leave as is
    #   All other bins (k=1..N/2-1): multiply by 2
    # For N odd:
    #   DC bin (k=0): leave as is
    #   All other bins (k=1..(N-1)/2): multiply by 2
    one_sided_length = N // 2 + 1
    one_sided = []
    
    for k in range(one_sided_length):
        if k == 0:
            # DC bin
            one_sided.append(two_sided[k])
        elif k == N // 2 and N % 2 == 0:
            # Nyquist bin (only when N is even)
            one_sided.append(two_sided[k])
        else:
            # Double for k = 1 to floor((N-1)/2)
            one_sided.append(2.0 * two_sided[k])
    
    return one_sided
