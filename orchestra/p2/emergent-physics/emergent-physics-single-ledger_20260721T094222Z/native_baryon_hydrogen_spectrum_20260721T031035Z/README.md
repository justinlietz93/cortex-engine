# Native baryon and hydrogen spectrum package

This package continues the accepted Cortex Engine emergence chain from exact color singlets to whole-particle motion and the first hydrogen-like bound spectrum.

## Main result

The native epsilon color singlet, Wilson graph kinetic term, color tension, scalar mass baseline, and unit-charge Gauss geometry jointly produce:

- a finite propagating `uud` baryon packet with rest mass `4.415791491490028` in current native units;
- exact spin-`1/2` nucleon and spin-`3/2` Delta channels;
- hydrogen-like `1s`, `2s`, and `2p` bound states with maximum relative energy error `1.09e-5` against the exact Coulomb spectrum;
- a nonzero `2p → 1s` dipole matrix element with relative error `1.48e-5`;
- a native photon wavenumber and wavelength obtained from the already-measured light speed `1/6`.

All `9/9` research gates and `19/19` tests pass.

## Exact boundary

The current accepted Hamiltonian is spin-flavor blind. It separates the nucleon and Delta representation channels but does not split their masses. No hyperfine term was added.

## Layout

- `NATIVE_BARYON_HYDROGEN_SPECTRUM_REPORT.md`: complete derivation and interpretation.
- `source/`: primary numerical implementation, independent SymPy audit, and notebook builders.
- `notebooks/`: source and executed no-I/O observatory notebook.
- `formal/`: Lean 4 theorem surface.
- `results/`: CSV and JSON certificates.
- `figures/`: nine individual figures.
- `tests/`: independent unit and package-result tests.
- `upstream_snapshots/`: accepted emergence-history summaries used as custody anchors.
- `evidence/`: input and upstream hashes.
- `validation/`: reproduction records.

## Reproduce

```bash
./REPRODUCE.sh
```

The script reruns the numerical research, independent symbolic audit, and tests, rebuilds the no-I/O notebook source, and verifies every output cell in the supplied executed notebook without changing the Cortex Engine.
