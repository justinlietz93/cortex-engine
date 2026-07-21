# Lean 4 companion

`BaryonHydrogen.lean` formalizes the exact arithmetic layer used by the package:

- `uud = +1`, `udd = 0`, and proton–electron neutrality;
- the Coulomb relation `E₂ = E₁/4`;
- the exact `2p → 1s` transition gap;
- negativity of the attractive ground energy for positive reduced mass and nonzero coupling;
- positivity of the exact dipole matrix element;
- the spin/isospin Casimir labels `3/4` and `15/4`.

The finite sparse-spectrum claims are certified by the independent Python and SymPy executables rather than asserted as Lean axioms. A Lean toolchain was not available in the build container, so this file is supplied as a theorem-shaped Mathlib companion and is marked **not locally compiled** in the validation record.
