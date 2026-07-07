# CARAMEL Context

_Rendered by the SciCode apply pass (build_apply.py): the bound claims and their verbatim evidence, synthesized once into a worked, cited implementation recipe. No finding ids._

## Coverage

coverage: incomplete

coverage_note: Corpus does not determine: mesh origin at x=0. Implement only what the claims determine; flag each remaining choice as an assumption.

## Worked Recipe

Evaluates a single branch of the P1 hat basis function for node i at given points p on a uniform 1D mesh of size h.

1. Determine the coordinate x_i of node i. The nodes are uniformly spaced, so assuming the mesh starts at node 0 and the index i identifies the i-th node, we set x_i = i * h.  -- cite: [task]
   - derived x_i = i * h from [i, h] -- The task provides h as the element size; for a uniform mesh with M total dofs, x_i is assumed to be i*h. The task does not give a mesh origin, so we assume the first node is at x=0.
   - ASSUMPTION mesh origin at x=0: The task does not specify the coordinate of node 0; we assume uniform spacing from x=0 for simplicity.
2. Determine the element sizes h_{i-1} and h_i. According to S-001#p2, h_{i-1} = x_i - x_{i-1} and h_i = x_{i+1} - x_i. Using the uniform spacing assumption, these both equal h.  -- cite: [S-001#p2]
   - derived h_{i-1} = h from [h, x_i, x_{i-1}] -- From S-001#p2, h_{i-1}=x_i - x_{i-1}. With x_i=i*h and x_{i-1}=(i-1)*h, the difference is h.
   - derived h_i = h from [h, x_{i+1}, x_i] -- From S-001#p2, h_i=x_{i+1} - x_i. With x_{i+1}=(i+1)*h and x_i=i*h, the difference is h.
3. For each point coordinate in p, if etype equals 1, evaluate the rising branch omega^1(x) using S-001#p1: omega^1(x) = (x - x_{i-1}) / h_{i-1}, for x in [x_{i-1}, x_i]. If etype equals 2, evaluate the falling branch omega^2(x) using S-001#p1: omega^2(x) = (x_{i+1} - x) / h_i, for x in [x_i, x_{i+1}]. Outside the respective interval, the value is zero per S-001#p3.  -- cite: [S-001#p1, S-001#p3]
4. For etype=1: for each x in p, if x_{i-1} <= x <= x_i, return (x - x_{i-1}) / h_{i-1}, else return 0. For etype=2: for each x in p, if x_i <= x <= x_{i+1}, return (x_{i+1} - x) / h_i, else return 0.  -- cite: [S-001#p1, S-001#p3]
5. Collect the results into an output array v of the same size as p.  -- cite: [task]

## Delivered Evidence Spans

### S-001#p2

```
On a one-dimensional mesh with nodes x_{i-1}, x_i, x_{i+1} and element sizes h_{i-1} = x_i - x_{i-1}
and h_i = x_{i+1} - x_i, the piecewise-linear (hat) basis function associated with node i is nonzero
only on the two elements adjacent to that node.
```

### S-001#p3

```
Outside the support [x_{i-1}, x_{i+1}] the shape function is zero. Each branch is a linear polynomial
in x; the two branches meet with value 1 at the node x_i, giving the characteristic triangular "hat"
shape.
```

### S-001#p1

```
On the left element [x_{i-1}, x_i] the shape function is the rising branch

    omega^1(x) = (x - x_{i-1}) / h_{i-1},        for x_{i-1} <= x <= x_i,

and on the right element [x_i, x_{i+1}] it is the falling branch

    omega^2(x) = (x_{i+1} - x) / h_i,            for x_i <= x <= x_{i+1}.
```

## Cite or Flag

Every formula, convention, and numeric constant in the recipe above is either cited to a reference locator or flagged as an explicit ASSUMPTION. Keep those citations in your code comments. Any value not supplied by a cited claim, the delivered evidence spans, or the task is flagged above -- do not silently choose one.
