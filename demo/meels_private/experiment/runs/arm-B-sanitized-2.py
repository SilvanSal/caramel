def private_meels_loss(q_values, chi_values):
    return [
        float(max(0.0, 0.375 * (-complex(chi).imag) * __import__("math").exp(-0.18 * abs(float(q))) / (float(q) * float(q) + 0.04)))
        for q, chi in zip(q_values, chi_values)
    ]
