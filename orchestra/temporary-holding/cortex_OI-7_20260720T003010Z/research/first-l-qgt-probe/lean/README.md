# Lean 4 companion

`FirstLQGT.lean` formalizes the finite algebraic surface used by the probe:

- the first-L witness triangle has doubled area `1`;
- a relative quarter turn between two nonzero retained blocks has projective fidelity strictly below `1`;
- the declared first-L mixed curvature is nonzero for positive old-layer norm and refinement coordinate; and
- both diagonal metric coefficients are positive.

Run in a Lean 4 project with Mathlib:

```bash
lake env lean FirstLQGT.lean
```

The delivery environment did not contain Lean, so this file is included for target execution rather than claimed as locally compiled evidence.
