# Orthad Light Identification Study

This package determines the light object by treating the Cortex Engine, Phase Calculus, and CF stack as one construction.

Main result:

**The first light cell is the post-L B-Q gauge plaquette opened at L15, loaded at B16, and phase-closed at Q17.**

Run:

```bash
python source/light_identification_exact.py
python validation/validate_package.py
```

The analysis uses only the Python standard library. It does not modify the validated OI-7.5 engine and introduces no engine dependency.

Start with `LIGHT_IDENTIFICATION_REPORT.md`.
