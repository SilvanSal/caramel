import math

def onesided_psd(signal, fs):
    """
    One-sided power spectral density estimate using the reference periodogram convention.
    
    Parameters:
    signal: list of real floats
    fs: sampling frequency in Hz (float)
    
    Returns:
    List of floats of length len(signal)//2 + 1 containing the one-sided PSD.
    """
    N = len(signal)
    
    # Step 1: Detrend - subtract the mean from the signal
    mean = sum(signal) / N
    detrended = [x - mean for x in signal]
    
    # Step 2: Compute DFT (using standard DFT formula)
    # X[k] = sum_{n=0}^{N-1} x[n] * exp(-j*2*pi*k*n/N)
    dft = []
    for k in range(N):
        real_part = 0.0
        imag_part = 0.0
        for n in range(N):
            angle = -2.0 * math.pi * k * n / N
            real_part += detrended[n] * math.cos(angle)
            imag_part += detrended[n] * math.sin(angle)
        dft.append(complex(real_part, imag_part))
    
    # Step 3: Rectangular window (default) - w[n] = 1
    # Window power U = sum(w^2) = N
    U = N
    
    # Step 4: Compute two-sided PSD
    # PSD[k] = |X[k]|^2 / (fs * U)
    two_sided_psd = []
    for k in range(N):
        power = dft[k].real**2 + dft[k].imag**2
        psd_val = power / (fs * U)
        two_sided_psd.append(psd_val)
    
    # Step 5: Convert to one-sided by folding negative frequencies
    # Output length: floor(N/2) + 1
    output_len = N // 2 + 1
    one_sided = []
    
    for k in range(output_len):
        if k == 0:
            # DC bin - no doubling
            one_sided.append(two_sided_psd[0])
        elif k == N // 2 and N % 2 == 0:
            # Nyquist bin when N is even - no doubling
            one_sided.append(two_sided_psd[N // 2])
        else:
            # Double for the contribution from negative frequencies
            one_sided.append(2.0 * two_sided_psd[k])
    
    return one_sided
