def apply_low_pass_filter(image_array, frequency_threshold):
    '''Applies a low-pass filter to the given image array based on the frequency threshold.
    Input:
    image_array: 2D numpy array of float, the input image.
    frequency_threshold: float, the radius within which frequencies are preserved.
    Ouput:
    T: 2D numpy array of float, The spatial filter used.
    output_image: 2D numpy array of float, the filtered image in the original domain.
    '''
    M, N = image_array.shape
    
    # Compute the 2D FFT and shift zero frequency to center
    F = fft2(image_array)
    F_shifted = fftshift(F)
    
    # Create frequency grid
    u = np.arange(M) - M // 2
    v = np.arange(N) - N // 2
    U, V = np.meshgrid(u, v, indexing='ij')
    D = np.sqrt(U**2 + V**2)
    
    # Create the low-pass filter mask (exclude the threshold frequency)
    T = (D < frequency_threshold).astype(float)
    
    # Apply the filter in frequency domain
    F_filtered = F_shifted * T
    
    # Inverse shift and inverse FFT
    F_ishifted = ifftshift(F_filtered)
    filtered_image = np.real(ifft2(F_ishifted))
    
    return T, filtered_image
