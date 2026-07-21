# Lean 4 theorem surface

`NativeBaryonTransportHydrogen.lean` records the finite algebraic surface used by the package:

- exact `+1 + (-1) = 0` charge closure;
- exact attractive charge product;
- anticommuting wall-parallel and interface-normal Pauli axes;
- unit squares of those axes;
- the scalar mass-shell identity;
- negativity of the attractive Coulomb ground expression;
- transitivity of exact retained handoff.

Lean 4 was not installed in the package-construction environment, so this file is included as a theorem-shaped companion and is **not** claimed as locally compiled. The SymPy and executable numerical checks were run independently and are recorded under `evidence/`.
