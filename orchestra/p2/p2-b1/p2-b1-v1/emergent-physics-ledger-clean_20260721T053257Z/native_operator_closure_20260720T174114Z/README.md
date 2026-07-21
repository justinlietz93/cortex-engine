# Native Operator Closure

This package derives the first gauge, QGT, metriplectic, Dirac/chirality, two-mode, and interface-normal operators directly from the exact Orthad `L/B/Q` geometry.

## Reproduce

```bash
./REPRODUCE.sh
```

Expected final line:

```text
native operator closure reproduction: PASS
```

## Main files

- `NATIVE_OPERATOR_CLOSURE_REPORT.md` — complete result and interpretation
- `results/summary.json` — machine-readable summary
- `results/gate_matrix.json` — six direct passes and two sharply identified open representation constants
- `source/native_operator_closure.py` — exact recurrence and numerical operator derivation
- `source/symbolic_audit.py` — exact symbolic `Q/J`, `B/g`, and `B+L/M` identities
- `figures/` — six individual figures
- `tests/` — independent package and result tests

The package does not interpret primitive tick count as physical time.
