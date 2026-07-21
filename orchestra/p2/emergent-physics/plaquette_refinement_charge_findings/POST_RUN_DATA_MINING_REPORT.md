# Post-Run Mining of the Deep-Wide Data

This is a non-authoritative analysis addendum. The research ledger was not modified.

## Exact additional findings

### 1. Fibonacci custody of layer formation

All eleven terminal insertion coefficients satisfy exactly:

\[
c_A = \frac{F_{N_A}}{F_{N_A+2}},
\]

where \(N_A\) is the cumulative number of emitted `B` primitives. The deepest
layer uses \(N_A=17692\). This proves that
\(c_A\to\varphi^{-2}\) is carried by the primitive history itself.

### 2. Integer refinement charge of curvature

For every generated coarse/fine plaquette, define:

\[
m=(\#B)_{\mathrm{fine\ route}}-(\#B)_{\mathrm{coarse\ route}}.
\]

Across all 6,118 plaquettes, this exact integer equals the nearest logarithmic
curvature multiple. The distribution is:

- \(m=0\): 363
- \(m=1\): 2698
- \(m=2\): 3056
- \(m=3\): 1

The finite-depth factors are Fibonacci-product ratios and converge to:

\[
K \longrightarrow 2m\log\varphi.
\]

From coarse domain 3 onward, the maximum residual is at floating roundoff.
The plaquettes therefore carry a generated integer excess-refinement charge.

### 3. Sharpened chiral spectral law

The data support the stronger asymptotic law:

\[
\Delta_n\sim\frac{\pi^2}{(n+\sqrt5)^2},
\]

rather than only \(\pi^2/n^2\). At the deepest layer, the relative error falls
from `5.052398e-04` to
`9.301612e-08`.

### 4. Analytic localization coefficient

The retained geometric profile yields:

\[
\sqrt n\,R_n\longrightarrow
\sqrt{\frac{13\sqrt5-25}{10}}
=0.637878021842520.
\]

The deepest observed value is `0.637662190629462`.

### 5. Balanced closure cadence

After each domain boundary, the `B` load before `Q` is binary:
\(b_k\in\{1,2\}\). Writing \(b_k=1+s_k\), the extra-refinement density is:

\[
\nu=\log_\varphi 2-1=0.440420090412556.
\]

Across the deepest domain's
6142 post-boundary
closures, the complete prefix-discrepancy range is
`0.999858135011891`, below one.

### 6. Retained scale fixed point

The retained layer profile converges to:

\[
\sum_r x_r\to\varphi,
\qquad
\sum_r x_r^2\to\frac1{1-\varphi^{-4}}
=1.170820393249937.
\]

The adjacent relation-density error then halves from layer to layer. The last
measured error ratio is `0.500112960313128`.

## Strongest new statement

The previous run did not merely find nonunit plaquettes. It recorded:

\[
m=\Delta_B^{\mathrm{fine}}-\Delta_B^{\mathrm{coarse}},
\qquad
K\to2m\log\varphi.
\]

Curvature is organized by the exact excess number of native refinements taken
by one closure route relative to the other.
