import math

def onesided_psd(signal, fs):
    # Step 1: detrend (subtract mean)
    n = len(signal)
    mean = sum(signal) / n
    detrended = [x - mean for x in signal]
    
    # Step 2: compute DFT via direct summation (no FFT)
    # We need X[0..floor(N/2)] only
    half = n // 2 + 1
    
    dft = []
    for k in range(half):
        real_part = 0.0
        imag_part = 0.0
        for idx, x in enumerate(detrended):
            angle = 2.0 * math.pi * k * idx / n
            real_part += x * math.cos(angle)
            imag_part -= x * math.sin(angle)
        dft.append((real_part, imag_part))
    
    # Step 3: window power = N (rectangular window)
    U = float(n)
    
    # Step 4: density normalization factor = 1 / (fs * U)
    norm = 1.0 / (fs * U)
    
    # Step 5: build one-sided PSD
    psd = []
    for k in range(half):
        re, im = dft[k]
        power = (re * re + im * im) * norm
        
        # double except DC and Nyquist (if N even)
        if k == 0:
            pass
        elif n % 2 == 0 and k == n // 2:
            pass
        else:
            power *= 2.0
            
        psd.append(power)
    
    return psd
