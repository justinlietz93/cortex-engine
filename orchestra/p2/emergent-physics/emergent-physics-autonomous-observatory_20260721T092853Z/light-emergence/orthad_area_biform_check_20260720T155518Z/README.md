# Orthad Area-Bi-Form Check

This package checks the bridge between:

- the CF09 Berry-curvature electromagnetic field measured in OI-7.5;
- the rank-4 bi-form / fracton-string structure in JHEP 07 (2026) 034;
- the exact Cortex Engine relation geometry at `L15`, `L45`, and `L103`.

## Main result

All 17 declared gates pass. The first `L` creates 65 independent non-null closed-cycle generators, the CF09 light curvature has an exact rank-one bi-form lift over that cycle space, and all 65 first-interface cycles remain unchanged after retention through `L103`.

Read `CHECK_RESULT.md` first.

## Reproduce

```bash
python source/native_area_biform_probe.py
python validate_package.py
```

The probe uses only the Python standard library. Causal indices are dependency order, not physical time.
