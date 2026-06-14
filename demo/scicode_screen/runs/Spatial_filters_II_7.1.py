def apply_band_pass_filter(image_array, bandmin, bandmax):
    '''Applies a band pass filter to the given image array based on the frequency threshold.
    Input:
    image_array: 2D numpy array of float, the input image.
    bandmin: float, inner radius of the frequenc band
    bandmax: float, outer radius of the frequenc band
    Ouput:
    T: float,2D numpy array, The spatial filter used.
    output_image: float,2D numpy array, the filtered image in the original domain.
    '''
    # Get the dimensions of the input image
    M, N = image_array.shape
    
    # Compute the 2D FFT and shift zero frequency to center
    F = fft2(image_array)
    F_shifted = fftshift(F)
    
    # Create the frequency grid
    u = np.arange(M) - M // 2
    v = np.arange(N) - N // 2
    U, V = np.meshgrid(v, u)
    
    # Compute the distance from the center in frequency domain
    D = np.sqrt(U**2 + V**2)
    
    # Create the band pass mask: 1 inside the band, 0 outside, excluding min and max
    T = np.where((D > bandmin) & (D < bandmax), 1.0, 0.0)
    
    # Apply the mask in the frequency domain
    G_shifted = F_shifted * T
    
    # Inverse shift and inverse FFT to get back to spatial domain
    G = ifftshift(G_shifted)
    filtered_image = np.real(ifft2(G))
    
    return T, filtered_image
