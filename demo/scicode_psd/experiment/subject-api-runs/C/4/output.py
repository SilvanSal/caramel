import math

def onesided_psd(signal, fs):
    N = len(signal)
    if N == 0:
        return []
    
    # constant detrend
    mean = sum(signal) / N
    x = [v - mean for v in signal]
    
    # DFT via direct summation (real input)
    X = []
    for k in range(N // 2 + 1):
        re = 0.0
        im = 0.0
        for n in range(N):
            angle = 2.0 * math.pi * k * n / N
            re += x[n] * math.cos(angle)
            im -= x[n] * math.sin(angle)  # DFT definition: sum x[n] * exp(-j*2*pi*k*n/N)
        X.append(re + 1j * im)
    
    # boxcar window power U = N
    U = N
    
    # density normalization: |X|^2 / (fs * U)
    psd = []
    for k in range(N // 2 + 1):
        val = (X[k].real**2 + X[k].imag**2) / (fs * U)
        # one-sided folding: multiply by 2 except DC and Nyquist
        if k == 0:
            pass
        elif k == N / 2:  # Nyquist for even N
            pass
        else:
            val *= 2.0
        psd.append(val)
    
    return psd
