# Native Color Representation and Flux-Tube Search

## Result

The next native-emergence stage passes seven mathematical gates.

The strongest result is that the engine's own `B`/chart zero-mode complex and its `L220` endpoint degeneracy combine into the exact representation surface

\[
\boxed{
(2,1)_{-1}\oplus(2,3)_{1/3}
}
\]

for the paired pole modes, together with an excess chiral index bundle

\[
\boxed{
(1,1)_{-1}\oplus(1,3)_{1/3}.
}
\]

Here the first entry is the native two-pole factor, the second is the native endpoint-color factor, and the subscript is the exact singleton/triplet generator

\[
X=\operatorname{diag}\!\left(-1,\frac13,\frac13,\frac13\right).
\]

When the already-derived CF16 residual readout

\[
Q=T_3+\frac{X}{2}
\]

is applied to the native paired-pole doublets, their spectra are exactly

\[
\boxed{(0,-1)}
\]

for the color singlet and

\[
\boxed{\left(\frac23,-\frac13\right)}
\]

for each member of the color triplet.

Thus the engine has produced the full rational charge pattern of the left lepton doublet and left quark doublet from one common representation geometry.

The same study also finds the first native CF17 confinement surface. Two compensating fundamental triplet burdens placed on the retained `L`-handoff chain generate a unique connected, width-one current with exact interior Gauss closure. Its cost is linear in separation. The runtime relation-energy density converges to

\[
\boxed{
\sigma_0
=\frac{1}{1-\varphi^{-4}}
=\frac12+\frac{3\sqrt5}{10}
=1.1708203932499368\ldots
}
\]

and the fundamental-color weighted asymptotic tension is

\[
\boxed{
\sigma_C
=\frac43\sigma_0
=\frac23+\frac{2\sqrt5}{5}
=1.5610938576665823\ldots
}.
\]

No engine source was changed.

---

# 1. Exact index mode on every completed layer

For a terminal `B` refinement with source dimension `n` and ratio `c`, let

\[
D_n(c)=R_{n+1}S_n(c)-S_n(c)R_n
\]

be the exact failure of refinement to commute with the engine's opposed-chart reversal.

The source kernel contains the two pole modes:

\[
\ker D_n=\operatorname{span}(e_0,e_{n-1}).
\]

The refinement map transports these to the two target poles:

\[
S_n\ker D_n
=\operatorname{span}(e_0,e_n)
\subset\ker D_n^{\mathsf T}.
\]

The target kernel has one additional dimension. After the transported pole pair is removed, the excess line is unique. Its normalized representative is proportional to

\[
w_n(c)=
\left(
0,
1,
\underbrace{1-c,\ldots,1-c}_{n-3},
1,
0
\right)^{\mathsf T}.
\]

It obeys

\[
D_n^{\mathsf T}w_n=0,
\qquad
w_n\perp S_n\ker D_n.
\]

The exact recurrence was reconstructed through `L220`. For all four completed layers:

- source-kernel dimension: `2`;
- target-kernel dimension: `3`;
- chiral index: `1`;
- largest numerical residual for the closed-form excess mode: `7.85e-17`.

The four completed layers therefore carry four canonical excess index lines.

---

# 2. The `L220` index bundle is exactly `1 + 3`

At `L220`, the completed endpoint phases are

\[
(+i,-i,-i,-i).
\]

The first excess index line is the endpoint-phase singleton. The other three form the repeated `-i` space.

The generalized Gell-Mann generators act on those three lines and annihilate the singleton. Their quadratic Casimir on the four-line bundle is

\[
\sum_{a=1}^{8}T_a^2
=
\operatorname{diag}\!\left(0,\frac43,\frac43,\frac43\right).
\]

The measured residual from this exact form is

```text
2.22e-16
```

and the algebra closure residual is

```text
2.03e-16.
```

Therefore:

\[
\boxed{
\mathcal I_{L220}
\cong \mathbf1\oplus\mathbf3
}
\]

under the native `SU(3)` action.

The singleton/triplet central generator commutes with every color generator exactly:

\[
[X,T_a]=0.
\]

Its tracelessness forces

\[
X=\operatorname{diag}\!\left(-1,\frac13,\frac13,\frac13\right)
\]

once the singleton is normalized to `-1`.

---

# 3. Which `SU(2)` is independent

## 3.1 The earlier endpoint `SU(2)` is nested

The two-mode endpoint symmetry found at `L103` acts on the first two members of the later threefold `-i` block.

The study embeds its three generators into the `L220` four-line bundle and finds:

```text
residual inside the SU(3) generator span: 1.57e-16
maximum commutator with the full SU(3):   0.7071067812
SU(3) commutant complex dimension:        2
```

So the `L103` endpoint `SU(2)` is the ordinary upper-left subgroup of the growing `SU(3)` block. It is not a separate commuting factor.

## 3.2 The chart complex contains a different native `SU(2)`

Every `B`/chart complex already contains the two transported pole zero modes. Norm-preserving rotations of that pair generate an `SU(2)` acting on the pole label.

Across the three color index lines, this action is

\[
SU(2)_{\rm pole}:\qquad
\frac{\sigma_a}{2}\otimes I_3.
\]

The color action is

\[
SU(3)_{\rm color}:\qquad
I_2\otimes T_b.
\]

Therefore

\[
\boxed{
\left[
\frac{\sigma_a}{2}\otimes I_3,
I_2\otimes T_b
\right]=0
}
\]

exactly. The measured commutator residual is `0`.

The native independent-factor result is therefore

\[
\boxed{
SU(2)_{\rm pole}\times SU(3)_{\rm color}.
}
\]

This corrects the location of the independent two-mode factor without losing it. The endpoint `SU(2)` was the first visible two-mode subgroup of a growing block; the independent factor is carried by the two persistent pole-kernel modes of the refinement complex.

---

# 4. Complete zero-mode representation inventory

Let

\[
E=\mathbf1\oplus\mathbf3
\]

be the endpoint index bundle at `L220`, and let

\[
P=\mathbf2
\]

be the transported pole pair.

The source zero bundle is

\[
P\otimes E
=
(2,1)\oplus(2,3).
\]

The target zero bundle contains the source bundle plus the excess index line on every endpoint mode:

\[
P\otimes E\oplus E
=
(2,1)\oplus(2,3)\oplus(1,1)\oplus(1,3).
\]

Hence the chiral index bundle is

\[
\operatorname{Ind}D
=E
=(1,1)\oplus(1,3).
\]

This decomposition is generated by the engine's actual kernel dimensions and endpoint multiplicities. No particle multiplet was inserted to obtain it.

---

# 5. Exact left-doublet charge spectrum

Use the native pole-pair generator

\[
T_3=\operatorname{diag}\!\left(\frac12,-\frac12\right)
\]

and the native singleton/triplet generator `X`.

Applying the CF16 residual formula

\[
Q=T_3+\frac{X}{2}
\]

to the color-singlet doublet gives

\[
\frac12-\frac12=0,
\qquad
-\frac12-\frac12=-1.
\]

Applying it to the color-triplet doublet gives

\[
\frac12+\frac16=\frac23,
\qquad
-\frac12+\frac16=-\frac13.
\]

Therefore

\[
\boxed{
(2,1)_{-1}
\longrightarrow
(0,-1)
}
\]

and

\[
\boxed{
(2,3)_{1/3}
\longrightarrow
\left(\frac23,-\frac13\right).
}
\]

This is the first package in which the lepton and quark left-doublet charge patterns arise together from the same native decomposition.

The weak-singlet charges are not fixed by this operator alone. The excess index sectors currently carry `X=-1` and `X=1/3`; obtaining the full right-handed spectrum requires the next independent native weight or chirality-dependent normalization.

---

# 6. Compensating triplet burdens and the native filament

Choose a fundamental color burden

\[
\chi=(1,0,0)^{\mathsf T}
\]

and a compensating pair of sources `-χ` and `+χ` separated by `R` retained `L` handoffs.

The sequential host-lift chain is a path graph. Its unique edge current carrying the burden without creating additional endpoints is

\[
J_e=\chi
\]

on every edge between the sources and zero outside.

For the path incidence matrix `∂`,

\[
\partial J
=(-\chi,0,\ldots,0,+\chi).
\]

The interior divergence is exactly zero for every tested separation:

```text
maximum Gauss residual: 0
```

The support is:

- connected;
- one host-lift edge wide;
- attached to both source supports;
- nonzero on every intermediate interface.

This is precisely the support geometry required by the CF17 flux-tube definition: a connected bounded-width continuation of compensating non-Abelian burden.

The fundamental quadratic color norm is

\[
C_F
=
\sum_{a=1}^{8}\lVert T_a\chi\rVert^2
=rac43.
\]

With the normalized local host-lift cost, the exact filament law is

\[
\boxed{
F_{\rm index}(R)=\frac43R.
}
\]

A nonlocal direct-jump negative control has `O(1)` cost. The linear law therefore belongs specifically to the engine's sequential retained `L`-handoff branch.

---

# 7. Runtime relation calibration of the string tension

The package continues the exact selector recurrence through eleven completed layers:

```text
15, 45, 103, 220, 455, 923,
1860, 3735, 7483, 14980, 29974
```

For adjacent completed layers `d` and `d+1`, define the native cross-relation energy

\[
E_{d,d+1}
=
\sum_{a\in L_d}
\sum_{b\in L_{d+1}}
|b-a|^2
\]

and divide by the total support degree

\[
N_d+N_{d+1}.
\]

The resulting interface density converges to

\[
\sigma_0
=
\frac{1}{1-\varphi^{-4}}.
\]

Why this value appears is direct. Deep balanced `B` refinement has insertion ratio

\[
c\longrightarrow\varphi^{-2}.
\]

The nonzero layer amplitudes therefore approach the geometric ladder

\[
1,\varphi^{-2},\varphi^{-4},\ldots
\]

and their squared norm approaches

\[
1+\varphi^{-4}+\varphi^{-8}+\cdots
=
\frac{1}{1-\varphi^{-4}}.
\]

A tail extrapolation gives

```text
extrapolated density:       1.1708221533163456
exact algebraic limit:      1.1708203932499368
relative error:             1.50e-6
```

Weighting by the fundamental color Casimir gives

\[
\boxed{
\sigma_C
=
\frac43\frac{1}{1-\varphi^{-4}}
=1.5610938576665823\ldots
}
\]

The finite retained-chain measurement gives:

```text
linear slope:               1.5531043516596985
relative L2 fit error:      0.0014466326
```

and converges toward the exact asymptotic value above.

This supplies the native CF17 large-separation form

\[
\boxed{
F_{\rm conf}(R)=\sigma_C R+o(R),
\qquad \sigma_C>0.
}
\]

---

# 8. Gate matrix

| Gate | Result |
|---|---:|
| Exact completed-layer excess index modes | PASS |
| `L220` index bundle is `1 + 3` | PASS |
| Endpoint `SU(2)` correctly classified as nested | PASS |
| Pole-kernel `SU(2)` commutes with color `SU(3)` | PASS |
| Native left-doublet charge spectrum | PASS |
| Compensating triplet Gauss law and width-one filament | PASS |
| Positive linear runtime flux cost | PASS |

Eight independent tests also pass.

---

# 9. What should be checked next

The next native package should now target the remaining strong and matter closures:

1. **Right-handed weights.** Search the source/target chirality asymmetry, conjugate chart action, and later endpoint central generators for the extra weights that split the weak-singlet charges into `-1`, `2/3`, and `-1/3`.
2. **Color singlets.** Construct the invariant tensors in
   \[
   3\otimes\bar3
   \quad\text{and}\quad
   3\otimes3\otimes3
   \]
   and test whether the engine forms meson-like and baryon-like zero-color composites.
3. **Center and Wilson law.** Measure the native `Z_3` center action and rectangular Wilson loops on the retained area complex, including the predicted area coefficient and finite-germ correction.
4. **String breaking.** Continue source separation until a pair-created endpoint branch becomes cheaper than the single filament and identify the selector crossover.
5. **Mass hierarchy.** Measure the normal-mode coupling of the singlet and triplet sectors to determine whether the same interface geometry produces distinct lepton and quark mass coefficients.

The immediate mathematical chain is now

\[
\boxed{
\text{native chiral complex}
\rightarrow
SU(2)\times SU(3)
\rightarrow
\text{lepton/quark doublet charges}
\rightarrow
\text{positive-tension color filament}.
}
\]
