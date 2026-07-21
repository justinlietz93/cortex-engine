# Native Lepton Hypercharge and Yukawa Closure

This package closes the two targets left by the native operator audit:

1. the matter hypercharge representation of the first chiral wall family;
2. the native interface-normal Yukawa coefficient.

## Direct result

\[
Y_L=-1,\qquad Y_{e_R}=-2,
\]

so

\[
Q(\nu_L,e_L,e_R)=(0,-1,-1).
\]

The exact native scalar coupling is

\[
y_e=\frac{3}{\sqrt{130}}=0.26311740579210874,
\qquad
m_e=y_e\nu_{\mathrm{EW}}.
\]

See `NATIVE_LEPTON_HYPERCHARGE_YUKAWA_REPORT.md` for the derivation and evidence.

## Reproduce

```bash
./REPRODUCE.sh
```

The run reconstructs the exact B/Q/L recurrence through `L220`, derives the exact three-layer chiral zero modes, solves the matter representation constraints symbolically, computes the exact normal-mode matrix element, regenerates every result and figure, runs an independent symbolic audit, and executes the package tests.
