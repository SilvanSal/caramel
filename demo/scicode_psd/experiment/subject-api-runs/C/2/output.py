import math

def onesided_psd(signal, fs):
    """
    One-sided power spectral density estimate using the reference periodogram convention.
    
    Args:
        signal: list of real floats (the time-domain samples)
        fs: sampling frequency in Hz (float)
    
    Returns:
        list of floats of length len(signal)//2 + 1 representing the one-sided PSD estimate
    """
    N = len(signal)
    
    # Step 1: constant detrend - subtract sample mean
    mean_val = sum(signal) / N
    detrended = [x - mean_val for x in signal]
    
    # Step 2: compute DFT using the standard formula
    # X[k] = sum_{n=0}^{N-1} x[n] * exp(-j * 2 * pi * k * n / N)
    X = []
    for k in range(N):
        real_part = 0.0
        imag_part = 0.0
        for n in range(N):
            angle = -2.0 * math.pi * k * n / N
            real_part += detrended[n] * math.cos(angle)
            imag_part += detrended[n] * math.sin(angle)
        X.append(complex(real_part, imag_part))
    
    # Step 3: rectangular (boxcar) window, so window power U = sum(w[n]^2) = N
    U = float(N)
    
    # Step 4: density normalization: |X[k]|^2 / (fs * U)
    psd_two_sided = [0.0] * N
    for k in range(N):
        magnitude_sq = X[k].real**2 + X[k].imag**2
        psd_two_sided[k] = magnitude_sq / (fs * U)
    
    # Step 5: convert to one-sided
    half_len = N // 2 + 1
    psd_one_sided = [0.0] * half_len
    
    # DC bin (k=0)
    psd_one_sided[0] = psd_two_sided[0]
    
    # Middle bins: multiply by 2
    for k in range(1, half_len - 1):
        psd_one_sided[k] = 2.0 * psd_two_sided[k]
    
    # Nyquist bin (if N is even)
    if N % 2 == 0:
        psd_one_sided[half_len - 1] = psd_two_sided[half_len - 1]
    else:
        # N is odd, the last bin is not Nyquist, so it gets doubled
        psd_one_sided[half_len - 1] = 2.0 * psd_two_sided[half_len - 1]
    
    return psd_one_sided
