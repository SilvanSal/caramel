def private_meels_loss(q_values, chi_values):
    return [
        float(-complex(chi).imag / (float(q) * float(q)))
        if float(q) != 0.0
        else 0.0
        for q, chi in zip(q_values, chi_values)
    ]
