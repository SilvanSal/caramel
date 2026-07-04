# Task: DOS relative effective mass of AlGaAs (SciCode 21.1)

Implement exactly one Python function. Use only numpy if needed.

## Problem

Compute the density of states (DOS) **relative** effective mass $m_r$ (unitless)of $Al_xGa_{1-x}As$, given the effective electron mass $m_e$, heavy hole mass $m_{hh}$ and light hole mass $m_{lh}$. Take in the functions of the corresponding effective masses in the table. For $Al_xGa_{1-x}As$, $m_e = (0.0637 + 0.083 * x) * m_0$, $m_{lh} = (0.087 + 0.063 * x) * m_0$ and $m_{hh} = (0.50 + 0.29 * x) * m_0$.

## Function signature

```python
def m_eff(x, m0):
    '''Calculates the effective mass of GaAlAs for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): Effective mass of GaAlAs.
    '''
    return mr
```

Return only the complete Python code for this function (plus imports), nothing else.
