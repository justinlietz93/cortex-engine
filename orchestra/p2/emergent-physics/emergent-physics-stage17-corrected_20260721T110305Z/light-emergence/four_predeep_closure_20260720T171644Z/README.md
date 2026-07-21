# Four Pre-Deep-Run Closure Package

This package executes the four local closure checks requested before large-scale Cortex Engine runs:

1. Maxwell field exchange, Poynting transfer, and exact energy retention through `L`.
2. `L45` wall charge, CF09 gauge covariance, and Coulomb response.
3. CF16 electroweak charge decomposition and interface-normal electron/neutral mass split.
4. Wall-mode fermionic exchange and the first photon absorption/emission channel.

All 18 declared physics gates pass, and 12 independent package/result tests pass.

Start with:

- `FOUR_PREDEEP_CLOSURE_REPORT.md`
- `results/summary.json`
- `results/gate_matrix.json`

Reproduce with:

```bash
./REPRODUCE.sh
```

The analysis uses Python, NumPy, SciPy, SymPy, and Matplotlib. These are analysis dependencies only. No Cortex Engine Cargo dependency or engine source was changed.
