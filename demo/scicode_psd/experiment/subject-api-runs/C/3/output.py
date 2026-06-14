import math

def onesided_psd(signal, fs):
    N = len(signal)
    # Detrend: subtract mean
    mean_val = sum(signal) / N
    x = [val - mean_val for val in signal]
    
    # DFT via standard DFT formula (no FFT, since standard library only)
    def dft(x):
        N = len(x)
        X = [0.0 + 0.0j] * N
        for k in range(N):
            sum_re = 0.0
            sum_im = 0.0
            for n in range(N):
                angle = -2 * math.pi * k * n / N
                sum_re += x[n] * math.cos(angle)
                sum_im += x[n] * math.sin(angle)
            X[k] = sum_re + sum_im * 1j
        return X
    
    X = dft(x)
    
    # Two-sided PSD with density scaling: |X|^2 / (fs * N) because U = N for boxcar
    U = N  # boxcar window power
    two_sided = [0.0] * N
    for k in range(N):
        # squared magnitude
        mag_sq = X[k].real**2 + X[k].imag**2
        two_sided[k] = mag_sq / (fs * U)
    
    # One-sided: length floor(N/2) + 1
    output_len = N // 2 + 1
    onesided = [0.0] * output_len
    
    # DC bin (k=0) - do not double
    onesided[0] = two_sided[0]
    
    for k in range(1, output_len):
        if k == N - k:  # Nyquist when N even
            onesided[k] = two_sided[k]
        else:
            onesided[k] = 2.0 * two_sided[k]
    
    return onesided
