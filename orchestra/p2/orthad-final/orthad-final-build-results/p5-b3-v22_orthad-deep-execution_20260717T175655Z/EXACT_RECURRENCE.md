# Exact recurrence executed

[CURRENT-CANON RESULT]

The executable state is an ordered finite completed-layer stack and one active layer.

For the active layer `D_A`:

```text
B: insert one exact determination at the active front using u/(u+v)
Q: multiply every active determination by i
L: append the complete active layer to the ordered completed stack and open (0,1)
```

Every completed layer is unchanged by later `B` and `Q` operations. Each layer carries its plus reading in retained order, its minus reading in reversal order, and the two directed transfers are the corresponding reversal maps.

For layer sizes `n_0,...,n_r`, the exact retained cardinalities used by the deep runner are:

```text
S = sum n_a
Q2 = sum n_a^2
within = sum n_a(n_a-1)/2 = (Q2-S)/2
directed_cross = sum_(a != b) n_a n_b = S^2-Q2
total_relation = within + directed_cross
```

These are not substitute relations. They are exact cardinalities of the accepted complete typed relation blocks. Any individual point, chart image, transfer image, or relation placement can be regenerated from the deterministic domain schedule and the accepted local recurrence.

The native runner uses certified rational lower and upper bounds for

```text
lambda = log(2)/log(phi)
beta = log(5)/(2 log(phi)) - 3/2
```

at 96 fractional bits. At each primitive tick it computes both bounding decisions. A tick is accepted only when both bounds select the same exact floor or ceiling. The billion-tick execution produced zero ambiguous decisions.
