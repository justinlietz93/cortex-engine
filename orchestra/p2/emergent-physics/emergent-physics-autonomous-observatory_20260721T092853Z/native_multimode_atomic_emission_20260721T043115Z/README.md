# Native Multimode Atomic Emission

This package continues the accepted native atomic absorption/emission chain with the complete radial atom and 64 simultaneously retained exact domain-16 packet harmonics.

## Main observation

An initially excited generated `2p_z` atom begins with zero incoming packet occupation and transfers

```text
0.9986093079469734
```

of its one-excitation burden into generated packet modes by the exact domain-16 `L` handoff. Harmonic 25 is the largest emitted mode.

## Constructive custody

Every matrix entry is fixed by:

- the exact lifted-object `B/Q/L` source envelope;
- the accepted native `U(1)` radial atom;
- the accepted charge-current dipoles;
- the exact generated mode phases and frequencies;
- retained `L` custody.

SymPy, Lean, tests, and notebook calculations verify these generated structures.

## Package layout

- `NATIVE_MULTIMODE_ATOMIC_EMISSION_REPORT.md`: full derivation and result
- `CURRENT_CANON.md`: accepted chain with this stage added
- `GOVERNING_RULE.md`: constructive custody rule
- `source/`: recurrence reconstruction, observatory, symbolic audit, notebook builders
- `results/`: machine-readable measurements and gate matrix
- `figures/`: eight standalone figures
- `notebooks/`: source and executed no-I/O observatory notebook
- `formal/`: Lean 4 theorem surface
- `tests/`: unit and package tests
- `upstream_snapshots/`: immediate accepted input surfaces
- `evidence/`: validation and reproduction logs
- `MANIFEST_SHA256.txt`: package integrity manifest

## Reproduce

```bash
./REPRODUCE.sh
```

To rebuild and execute the seven-claim notebook separately:

```bash
./REPRODUCE_NOTEBOOK.sh
```
