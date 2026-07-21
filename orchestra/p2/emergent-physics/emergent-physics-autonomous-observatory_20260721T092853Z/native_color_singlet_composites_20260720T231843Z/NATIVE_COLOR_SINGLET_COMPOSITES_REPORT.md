# Native Color-Singlet Composites and First Atomic Readiness

## Main result

The engine-derived endpoint color triplet now closes into the two exact color-neutral composite tensors required for hadronic matter:

\[
3\otimes\bar 3 = 1\oplus 8,
\qquad
3\otimes3\otimes3=1\oplus8\oplus8\oplus10.
\]

The invariant subspace is one-dimensional in both cases.

The meson singlet is

\[
|M\rangle=\frac1{\sqrt3}
\left(
|r\bar r\rangle+|g\bar g\rangle+|b\bar b\rangle
\right),
\]

which is the native tensor \(\delta^a{}_b\).

The baryon singlet is

\[
|B\rangle=\frac1{\sqrt6}\epsilon_{abc}|abc\rangle,
\]

which is the native tensor \(\epsilon_{abc}\).

For every one of the eight endpoint `SU(3)` generators,

\[
T_a^{(M)}|M\rangle=0,
\qquad
T_a^{(B)}|B\rangle=0.
\]

The numerical generator-action residuals are below machine precision, and the independent SymPy audit reduces them to exact zero.

## 1. Exact meson decomposition

On `3⊗3bar`, the total generators are

\[
T_a^{(M)}=T_a\otimes I-I\otimes T_a^*.
\]

Their common kernel has dimension one. The total quadratic Casimir

\[
C_2^{(M)}=\sum_{a=1}^8\left(T_a^{(M)}\right)^2
\]

has spectrum

\[
0^{\times1},\qquad 3^{\times8}.
\]

Therefore the native endpoint product decomposes exactly as one singlet plus one octet.

The singlet color correlation is

\[
\left\langle M\middle|\sum_a T_a\otimes(-T_a^*)\middle|M\right\rangle
=-\frac43.
\]

The negative sign is the exact attractive singlet correlation. A single basis product such as `|r rbar>` is not invariant and has nonzero total Casimir expectation.

## 2. Exact baryon decomposition

On `3⊗3⊗3`, the total generators are

\[
T_a^{(B)}=
T_a\otimes I\otimes I+
I\otimes T_a\otimes I+
I\otimes I\otimes T_a.
\]

Their common kernel also has dimension one. The total Casimir spectrum is

\[
0^{\times1},\qquad 3^{\times16},\qquad 6^{\times10},
\]

which is exactly

\[
1\oplus8\oplus8\oplus10.
\]

Every quark pair in the epsilon singlet has correlation

\[
\langle T_i\cdot T_j\rangle=-\frac23.
\]

This follows independently from the exact matrix evaluation and from total-Casimir closure:

\[
0=C_2^{\rm total}
=3C_F+2\sum_{i<j}T_i\cdot T_j,
\qquad C_F=\frac43.
\]

Permutation symmetry makes all three pair values equal, hence each is `-2/3`.

### Load-bearing negative control

The symmetric RGB state

\[
\frac1{\sqrt6}\sum_{\pi\in S_3}|\pi(rgb)\rangle
\]

also contains one of each color and is neutral under the `Z3` center, but its total Casimir is `6`. It lies in the decuplet, not the singlet.

Therefore “one red, one green, one blue” is not enough. The antisymmetric epsilon orientation is the exact quantum singlet structure.

## 3. Native `Z3` center and triality

Let

\[
\omega=e^{2\pi i/3},\qquad \omega^3=1.
\]

The endpoint triplet transforms by `omega`; the antitriplet transforms by `omega^-1`. Therefore

\[
q:\ 1,
\qquad
\bar q:\ 2,
\qquad
q\bar q:\ 0,
\qquad
qqq:\ 0
\pmod 3.
\]

The meson and baryon tensors are center-neutral exactly. A single quark or two-quark sector has nonzero triality and cannot close into a compact exterior-flux-free state using center-neutral gauge excitations alone.

The symmetric RGB negative control proves that triality zero is necessary but not sufficient; full generator annihilation remains the decisive singlet gate.

## 4. Compact native flux support

The previous color package identified the exact fundamental burden norm

\[
C_F=\frac43
\]

and native relation-density tension

\[
\sigma_0=\frac1{1-\varphi^{-4}},
\qquad
\sigma_C=C_F\sigma_0.
\]

This package constructs the composite source currents directly on the retained sequential `L`-handoff chain.

### Meson

For a quark burden `Q` at the left endpoint and `-Q` at the right endpoint, the unique compact chain current is constant between the sources. It has exact interior Gauss closure, zero exterior current, width one, and cost

\[
F_M(R)=C_F R,
\qquad
F_M^{\rm calibrated}(R)=\sigma_C R.
\]

### Baryon

Use the exact traceless color burdens

\[
Q_r=|r\rangle\langle r|-\frac{I}{3},
\quad
Q_g=|g\rangle\langle g|-\frac{I}{3},
\quad
Q_b=|b\rangle\langle b|-\frac{I}{3},
\]

with

\[
Q_r+Q_g+Q_b=0,
\qquad
\|Q_r\|^2=\|Q_g\|^2=\|Q_b\|^2=C_F.
\]

For ordered source positions `x1<x2<x3`, the compact current carries one fundamental burden on each segment. Every one of the six epsilon color components has the same energy:

\[
F_B(x_1,x_2,x_3)=C_F(x_3-x_1),
\]

or

\[
F_B^{\rm calibrated}=\sigma_C(x_3-x_1).
\]

The current vanishes outside the outer sources and the center node closes exactly because the three burdens sum to zero.

### Negative controls

Single-quark, two-quark, and three-same-color sources have nonzero total burden. The incidence equation for a compact zero-exterior current has no solution. The least-squares Gauss residual remains strictly positive.

This directly links the native center/triality result to the retained confinement surface: only zero-total-burden sectors can terminate their flux compactly.

## 5. Exact first-generation composite charges

Using the already-closed quark charges

\[
Q_u=\frac23,
\qquad
Q_d=-\frac13,
\]

the meson channels are

\[
Q(u\bar u)=0,
\quad
Q(d\bar d)=0,
\quad
Q(u\bar d)=+1,
\quad
Q(d\bar u)=-1.
\]

The three-quark color-singlet channels are

\[
Q(uuu)=+2,
\quad
Q(uud)=+1,
\quad
Q(udd)=0,
\quad
Q(ddd)=-1.
\]

Thus the engine now contains exact colorless charge channels with the electric charges of a proton and neutron:

\[
\boxed{uud:+1},
\qquad
\boxed{udd:0}.
\]

These are not yet claimed as complete proton and neutron particles. The current package has closed color, electric charge, and compact confinement support. It has not yet derived the composite spin-flavor wavefunction, rest mass, propagation law, or stable excitation spectrum.

## 6. What the static confinement result does and does not establish

The positive linear cost provides a direct localization pressure: increasing the outer separation always increases energy.

However, on the one-dimensional retained chain,

\[
F_B=C_F(x_3-x_1)
\]

is independent of the middle source position. The color current therefore confines the outer span but leaves a middle-coordinate flat direction.

Moreover, if source co-location is admitted, linear tension alone favors zero span. If distinct host sites are required, it favors the minimum lattice span. Neither case supplies a nontrivial finite radius or an internal excitation spectrum by itself.

A particle-level baryon requires at least one additional same-unit native term:

- composite kinetic/propagation cost;
- short-distance or exclusion structure;
- native spin-flavor coupling;
- or a higher-dimensional retained support geometry that removes the chain flat direction.

This boundary is a result. It identifies the exact next missing operator rather than confusing representation closure with dynamical particle closure.

## 7. First atomic readiness

The accepted lepton sector contains a charge `-1` electron channel. Combining it with the exact color-singlet `uud` channel gives

\[
Q(uud)+Q(e^-)=+1-1=0
\]

and

\[
Q(uud)Q(e^-)=-1.
\]

The native Coulomb readout therefore has the attractive sign required for hydrogen-like binding.

At the effective continuum level, once a positive same-unit reduced mass `mu` and native electromagnetic coupling `alpha_native` are measured, the ordinary Coulomb descendant would have

\[
E_n=-\frac{\mu\alpha_{\rm native}^2}{2n^2}.
\]

That formula is a readiness statement, not a measured engine spectrum. The atom search now has all representation and charge prerequisites, but still requires:

1. a propagating localized `uud` baryon packet;
2. its native spin and rest mass;
3. a common-unit electromagnetic coupling;
4. the coupled baryon-electron eigenproblem;
5. photon emission and absorption between the resulting levels.

## 8. Validation

The package contains eight research gates:

1. unique exact meson singlet;
2. unique exact baryon singlet;
3. native `Z3` center and triality;
4. compact Gauss-closed meson/baryon flux with negative controls;
5. exact first-generation composite charges;
6. explicit static localization boundary;
7. hydrogen structural readiness without claiming an atom;
8. full upstream-history custody.

The executable source, independent SymPy audit, unit tests, notebook, figures, manifests, and fresh-extraction reproduction are included.
