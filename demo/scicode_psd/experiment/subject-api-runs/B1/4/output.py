import math
import cmath

def onesided_psd(signal, fs):
    """
    Compute the one-sided power spectral density estimate of a real signal
    using the standard periodogram method with rectangular window and detrending.
    
    Args:
        signal: list of real floats
        fs: sampling frequency in Hz
        
    Returns:
        list of floats of length len(signal)//2 + 1 representing the one-sided PSD
    """
    N = len(signal)
    
    # Detrend: subtract mean
    mean_val = sum(signal) / N
    detrended = [x - mean_val for x in signal]
    
    # Compute DFT using the standard formula
    # X[k] = sum_{n=0}^{N-1} x[n] * exp(-j*2*pi*k*n/N)
    X = []
    for k in range(N):
        real_part = 0.0
        imag_part = 0.0
        for n in range(N):
            angle = -2.0 * math.pi * k * n / N
            real_part += detrended[n] * math.cos(angle)
            imag_part += detrended[n] * math.sin(angle)
        X.append(complex(real_part, imag_part))
    
    # Compute two-sided power: |X[k]|^2
    power_two_sided = [abs(x)**2 for x in X]
    
    # Window power U for rectangular window: U = sum_n w[n]^2 = N
    U = N
    
    # Normalize to power spectral density: |X[k]|^2 / (fs * U)
    psd_two_sided = [p / (fs * U) for p in power_two_sided]
    
    # Convert to one-sided PSD
    # For real signals, we fold negative frequencies onto positive ones
    # DC (k=0) and Nyquist (k=N/2 when N even) are NOT doubled
    output_len = N // 2 + 1
    psd_one_sided = []
    for k in range(output_len):
        if k == 0:
            # DC bin - no doubling
            psd_one_sided.append(psd_two_sided[0])
        elif k == N // 2 and N % 2 == 0:
            # Nyquist bin when N is even - no doubling
            psd_one_sided.append(psd_two_sided[N // 2])
        else:
            # Other bins - multiply by 2 to conserve total power
            psd_one_sided.append(2.0 * psd_two_sided[k])
    
    return psd_one_sided
