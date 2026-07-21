# Lean 4 theorem surface

`ColorSingletComposites.lean` formalizes the finite exact arithmetic claims that do not require a full matrix representation library:

- three-color burden closure;
- meson and baryon `Z3` triality;
- exact `uud`, `udd`, charged-meson, and neutral `uud+e` charges;
- chain-span telescoping and positive-tension monotonicity.

The full `SU(3)` generator annihilation and Casimir decompositions are independently checked exactly in `source/symbolic_audit.py` with SymPy.

Lean was not installed in the package-construction environment, so this file is provided as an implementable Mathlib theorem surface and is not marked compiled here.
