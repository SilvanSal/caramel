def private_meels_loss(q_values, chi_values):
    loss_intensity = []
    for q, chi in zip(q_values, chi_values):
        if q == 0:
            intensity = 0.0
        else:
            intensity = float(-chi.imag) / (q * q)
        loss_intensity.append(intensity)
    return loss_intensity
