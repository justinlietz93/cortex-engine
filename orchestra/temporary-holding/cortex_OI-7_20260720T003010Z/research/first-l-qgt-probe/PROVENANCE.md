# Provenance

Parent delivery:

```text
cortex_OI-6_20260718T221744Z.zip
SHA-256 ad1f9d9b0c17b4e720d4546fab24c0aa6834142de66e3cc1de6640c41d16f770
```

The OI-7 research branch was added without changing the accepted recurrence,
persistence format, Cortex read boundary, world-admission registry, or frozen
CP0 through CP20 tree.

Evidence classes:

- `orthad-engine/.../oi7_first_l_qgt_probe.rs`: actual-engine target probe;
- `exact_oracle.py`: independently executed exact recurrence witness;
- `sympy_first_l_qgt.py`: independently executed exact algebra witness;
- `notebooks/first_l_qgt_probe.executed.ipynb`: independently executed
  no-I/O inspection surface;
- `lean/FirstLQGT.lean`: target formalization surface, not executed in the
  delivery environment;
- `results/` and `figures/`: generated evidence from the exact oracle and
  symbolic checks.
