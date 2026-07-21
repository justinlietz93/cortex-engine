# Native Baryon Relation Dynamics

## Main result

The prior one-dimensional source-chain readout flattened the baryon by replacing the lifted Orthad relation state with three externally placed point burdens. That quotient preserved confinement but erased the operator that had already generated the chiral matter modes.

Restoring the exact `B`/chart relation operator closes the supposed gap.

For a source layer of dimension `n`, let

\[
S_n(c):\mathbb C^n\rightarrow\mathbb C^{n+1}
\]

be the actual `B` insertion map and let `R_n` be the actual chart reversal. The native defect is

\[
D_n(c)=R_{n+1}S_n(c)-S_n(c)R_n.
\]

This is not a proposed kinetic operator. It is the already-accepted noncommutation operator whose index generated the native chiral matter line.

Its target kernel has exactly three dimensions:

1. the transported left pole;
2. the transported right pole;
3. one excess chiral mode.

After the two pole directions are removed, the chiral kernel is exactly one-dimensional. Its normalized vector is

\[
\chi_{n,c}
=
\frac{1}{\sqrt{Z_{n,c}}}
\left(
0,
1,
\underbrace{1-c,\ldots,1-c}_{n-3},
1,
0
\right),
\qquad
Z_{n,c}=2+(n-3)(1-c)^2.
\]

The symbolic audit proves

\[
D_n(c)^\dagger\chi_{n,c}=0
\]

for symbolic `c` across `n=3,…,12`, with generic rank `n-2`, source nullity `2`, and target nullity `3` in every case.

At `L220`, the three native color lines are the three retained `-i` endpoint-index lines. Their exact final-`B` source dimensions are

\[
n_1=19,
\qquad
n_2=35,
\qquad
n_3=70.
\]

Therefore the full lifted color triplet already carries three fixed chiral relation profiles

\[
\chi_1,
\qquad
\chi_2,
\qquad
\chi_3.
\]

There is no free middle-quark coordinate in this state.

## 1. The native three-body relation operator

For each color line, define the positive target relation operator

\[
K_a=D_aD_a^\dagger.
\]

Restricting away the two transported pole coordinates leaves

\[
\dim\ker K_a^{\mathrm{chiral}}=1,
\qquad
\ker K_a^{\mathrm{chiral}}=\operatorname{span}\{\chi_a\}.
\]

The three-body operator is the direct tensor lift of the same already-derived operator:

\[
K_B
=
K_1\otimes I\otimes I
+
I\otimes K_2\otimes I
+
I\otimes I\otimes K_3.
\]

Because each term is positive, a tensor state has zero total relation energy exactly when every factor has zero relation energy. Hence

\[
\ker K_B^{\mathrm{chiral}}
=
\operatorname{span}\{
\chi_1\otimes\chi_2\otimes\chi_3
\},
\]

and

\[
\boxed{\dim\ker K_B^{\mathrm{chiral}}=1.}
\]

The first positive eigenvalues of the three factors are

\[
\Delta_1=0.02210506992646369,
\]

\[
\Delta_2=0.007130038276596189,
\]

\[
\Delta_3=0.0018917271634913992.
\]

For a positive Kronecker sum, the first composite excitation is the smallest factor excitation:

\[
\boxed{
\Delta_B
=
0.0018917271634913992.
}
\]

The baryon relation sector therefore has a unique internal ground line and a nonzero internal excitation gap.

## 2. Exact color and relation closure

The accepted color state is

\[
|\epsilon\rangle
=
\frac1{\sqrt6}\epsilon_{abc}|abc\rangle.
\]

It is annihilated by all eight total native endpoint `SU(3)` generators. The independent SymPy audit gives exact zero, while the numerical maximum residual is below machine precision.

The complete internal state is

\[
|B_{\mathrm{native}}\rangle
=
|\epsilon\rangle
\otimes
\chi_1\otimes\chi_2\otimes\chi_3.
\]

The color invariant space has dimension one. The chiral relation ground space has dimension one. Therefore

\[
\boxed{
\dim\mathcal H_{B,0}=1.
}
\]

This is the exact color-singlet relation ground state of the native `L220` baryon sector.

No external spatial wavefunction, graph kinetic term, constituent potential, or middle-source position was introduced.

## 3. Why the earlier flat direction appeared

Erasing `D_n` while retaining only three abstract interior position spaces gives the degeneracy

\[
(n_1-1)(n_2-1)(n_3-1)
=
18\cdot34\cdot69
=
42228.
\]

The one-dimensional point-source chain was a still narrower quotient of that erased-operator state. Its energy depended only on the outer source span, so the middle position was invisible.

Restoring the actual relation operator changes the ground multiplicity from

\[
42228
\quad\longrightarrow\quad
1.
\]

This is not an added solution. It is the difference between using the retained object and using a flattened readout.

### Negative controls

For every `L220` color line:

- the exact `χ` profile has relation residual below `1.2×10^-17`;
- a uniform interior profile has strictly positive relation cost;
- a one-ordinal shifted profile has strictly positive relation cost.

The exact excess mode is therefore selected by the native geometry rather than by a fitted ansatz.

## 4. Finite lifted baryon radius

Each `χ_a` is evaluated on the actual Gaussian-rational points of its completed Orthad layer. The mode vanishes at both outer endpoints and places its probability on the retained interior determinations.

The measured one-body RMS coordinates are

\[
R_1=0.13841291231132286,
\]

\[
R_2=0.10453355771464096,
\]

\[
R_3=0.07505170964596675.
\]

Combining their exact means and variances gives the lifted baryon internal radius

\[
\boxed{
R_B=0.10294554438931273
}
\]

in the native unit-endpoint coordinate.

This radius is not obtained by minimizing an inserted potential. It is the radius of the unique three-line relation ground state already selected by the Orthad.

## 5. Refinement scaling

The exact completed layers through `L455` have source dimensions

\[
10,
19,
35,
70,
140.
\]

The measured first relation gaps are

\[
0.06951103963464461,
0.02210506992646369,
0.007130038276596189,
0.0018917271634913992,
0.00048784337392140335.
\]

The log-log slope over the four deeper layers is

\[
-1.9105778192072487,
\]

and the scaled quantity at the deepest layer is

\[
n^2\Delta_n=9.561730128859505,
\]

within `3.12%` of

\[
\pi^2=9.869604401089358.
\]

The chiral-profile RMS coordinate has measured log-log slope

\[
-0.4764652386198812,
\]

and

\[
\sqrt n\,R_n=0.6328441758416008
\]

at the deepest completed layer.

Thus the same exact relation operator produces both:

- second-difference-like internal excitation scaling;
- narrowing geometric localization under retained refinement.

## 6. Physical meaning of the result

The engine had already generated:

- chiral quark lines;
- the color triplet;
- the unique epsilon singlet;
- fractional electric charges;
- positive-tension compact color closure.

This package now shows that those lines are not free point labels. Each carries a unique relation-localized chiral profile, and their exact tensor product has a unique gapped internal ground state.

The `uud` and `udd` sectors therefore now have:

1. exact color neutrality;
2. exact charges `+1` and `0`;
3. compact color flux;
4. a unique retained internal relation state;
5. a finite native radius;
6. a nonzero internal excitation gap.

These are native proton-charge and neutron-charge particle-state candidates, not merely charge combinations.

The next experiment is not to find or bolt on a particle operator. It is to evolve this already-closed state through the existing `Q/B/L` transport and measure its whole-state handoff, dispersion, and coupling to the accepted charge-`-1` electron mode.

## 7. Validation

- `8/8` research gates passed.
- `11/11` independent tests passed.
- symbolic `Dᵀχ=0` checks passed for `n=3…12` with symbolic `c`;
- exact epsilon-generator actions reduce to zero;
- exact baryon pair correlations are `-2/3,-2/3,-2/3`;
- six executed notebook claim cells each produced an inline figure, numeric values, thresholds, and `PASS`;
- seven standalone figures are included;
- all eleven prior accepted stages are embedded and hash checked;
- Cortex Engine source was not modified.
