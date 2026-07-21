# Lean 4 theorem surface

`BaryonRelationDynamics.lean` records the exact algebraic pieces used by the package:

- local cancellation underlying the symbolic `Dᵀχ=0` proof;
- uniqueness of a zero of the positive three-body Kronecker sum;
- product ground dimension `1`;
- the exact flattened degeneracy `42228` removed by the relation operator;
- exact `uud`, `udd`, and `Z3` arithmetic.

Lean is not installed in this construction environment, so the file is supplied as a Mathlib theorem surface and is not marked compiled. The independent SymPy audit verifies the matrix identities directly for symbolic `c` and `n=3…12`.
