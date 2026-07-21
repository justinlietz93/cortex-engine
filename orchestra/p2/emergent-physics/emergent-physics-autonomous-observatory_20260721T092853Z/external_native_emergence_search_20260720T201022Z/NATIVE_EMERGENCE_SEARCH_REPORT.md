# Cortex Native Emergence Search I

## Gauge cone, chiral refinement operator, and endpoint symmetry tower

## Result

The exact OI-7.5 recurrence produces three physical operator surfaces without changing the Cortex Engine:

1. **A two-dimensional gauge-support complex appears exactly at the first `L`.** The 45 pre-`L` relation cycles have zero area. At `L15`, 65 nonzero relation cycles appear and exactly 65 independent oriented faces fill them. The resulting nonzero geometry has

\[
H_0\cong\mathbb R,
\qquad H_1=0,
\qquad H_2=0,
\qquad \partial_1\partial_2=0.
\]

2. **`B` and the opposed charts generate a native graded Dirac-like operator.** The failure of refinement to commute with chart reversal has an exact chiral index of one for every nontrivial `B` event. Across 264 runtime `B` events:

\[
\dim\ker D_B=2,
\qquad
\dim\ker D_B^{\mathsf T}=3,
\qquad
\operatorname{ind}_\chi(D_B)=1.
\]

Its Hermitian lift anticommutes exactly with the grading supplied by the plus/minus chart split, commutes exactly with the `Q` phase action, and becomes gapless under refinement.

3. **The completed endpoint phases generate a non-Abelian degeneracy tower.** At `L103` the repeated `-i` block has dimension two and produces three traceless norm-preserving generators. At `L220` it has dimension three and produces eight. At `L455` it has dimension four and produces fifteen:

\[
3,
\qquad 8,
\qquad 15
=
\dim\mathfrak{su}(2),
\dim\mathfrak{su}(3),
\dim\mathfrak{su}(4).
\]

At `L220`, the unique traceless central generator that distinguishes the singleton `+i` mode from the threefold `-i` block is, after singleton normalization,

\[
\boxed{
X_{1|3}=\operatorname{diag}\!\left(-1,\frac13,\frac13,\frac13\right)
}.
\]

That is the exact rational singlet/triplet charge pattern expected of a lepton-versus-three-colour decomposition. The package does not insert that interpretation; it records the generator forced by the endpoint-phase multiplicities.

All six research gates and all seven package tests pass.

---

# 1. Exact runtime source

The study reimplements the exact OI-7.5 `PrimitiveState` and `AxisRelation` transition laws read-only:

- `B` inserts

\[
z_{\mathrm{new}}=\frac{u}{u+v}z_1
\]

at active position one and advances the denominator pair;

- `Q` sends every active point through

\[
z\mapsto iz;
\]

- `L` retains the entire active layer and opens a new active relation

\[
(0,1).
\]

The regenerated `L` indices are exactly

\[
15,
45,
103,
220,
455.
\]

No code was added to the Rust engine. The external package consumes the transition law and produces measurements.

---

# 2. Exact `Q/B/L` dynamical split

Let the native retained Gaussian norm be

\[
\mathcal N(\widehat\Xi)
=
\sum_{\text{all retained points }z}|z|^2.
\]

Every event through `L455` obeys:

\[
\Delta_Q\mathcal N=0,
\]

\[
\Delta_B\mathcal N=|z_{\mathrm{new}}|^2>0,
\]

\[
\Delta_L\mathcal N=1.
\]

The last equality is exact because `L` retains the old active layer without changing it and adds the new active endpoint of unit norm.

Thus the primitive dynamics itself separates into:

\[
\boxed{
Q=\text{reversible compact isometry},
\qquad
B,L=\text{strict retained-geometry growth}.
}
\]

The smallest positive `B` increment measured through the fifth `L` is approximately

\[
6.35\times10^{-117},
\]

but it never reaches zero.

The real form of `Q` is the ORS quarter-turn matrix

\[
J_Q=
\begin{pmatrix}
0&-1\\
1&0
\end{pmatrix},
\qquad
J_Q^2=-I,
\qquad
J_Q^4=I.
\]

Its continuous hull has complex weights `+1` and `-1`, supplying the conjugate minimal representations of the compact `U(1)` action.

---

# 3. What geometry appears at the first `L`

## 3.1 Immediately before `L`

At causal index 14, the active layer contains 11 distinct points on one complex axis. The nonzero support graph is complete:

\[
V=11,
\qquad E=55.
\]

Its cycle rank is

\[
\beta_1^{\mathrm{graph}}=E-V+1=45.
\]

All points are collinear, so there are no nonzero oriented faces:

\[
F_{\mathrm{area}}=0.
\]

The 45 relation loops are therefore geometrically unfilled.

## 3.2 Immediately after `L15`

`L15` retains the 11-point imaginary-axis layer and opens a new real-axis layer `(0,1)`. There are 13 labeled vertices. The two origins coincide geometrically, so their mutual edge has zero length and is removed from the nonzero support complex. The remaining counts are

\[
V=13,
\qquad
E=77,
\qquad
E-V+1=65.
\]

There are exactly 65 nonzero oriented triangles.

This equality is structural, not accidental. Let the new active endpoint `1` be the apex. The star from that apex to every other labeled vertex is a spanning tree. Every remaining nonzero edge joins two points on the retained imaginary axis, or joins the new origin to a nonzero retained point. Adding the apex to that edge produces one nonzero triangle. Therefore every non-tree edge has exactly one fundamental area face:

\[
F=E-(V-1)=65.
\]

Their boundary vectors are independent. The measured boundary ranks are

\[
\operatorname{rank}\partial_1=12,
\qquad
\operatorname{rank}\partial_2=65,
\]

with

\[
\partial_1\partial_2=0
\]

exactly. Hence

\[
\dim H_1
=E-\operatorname{rank}\partial_1-\operatorname{rank}\partial_2
=0,
\]

and

\[
\dim H_2
=F-\operatorname{rank}\partial_2
=0.
\]

The first `L` has therefore built a **contractible two-dimensional cone** from the previously one-axis relation system.

## 3.3 The same closure repeats

At later `L` events the exact equality continues:

| `L` | vertices | nonzero edges | cycle rank | nonzero faces |
|---:|---:|---:|---:|---:|
| 15 | 13 | 77 | 65 | 65 |
| 45 | 33 | 525 | 493 | 493 |
| 103 | 69 | 2,339 | 2,271 | 2,271 |
| 220 | 140 | 9,717 | 9,578 | 9,578 |
| 455 | 281 | 39,319 | 39,039 | 39,039 |

At every tested handoff, the new orthogonal endpoint cones off the complete nonzero cycle space.

This is the native support required for discrete gauge geometry: point potentials live on vertices, connection data live on edges, curvature lives on faces, and the exact boundary-of-boundary identity supplies gauge closure.

---

# 4. Native field oscillation

After `L15`, the completed geometry remains on the imaginary axis. The active endpoint follows

\[
1,
\quad i,
\quad -1,
\quad -i,
\quad 1,
\ldots
\]

under successive `Q` actions.

Therefore:

- at even phase position `k`, the active and completed axes are orthogonal and the area complex is nonzero;
- at odd `k`, all points are collinear and the instantaneous oriented areas vanish;
- after two `Q` actions, the area orientation reverses;
- after four, it returns.

`B` increases the number and strength of area cells without changing their current orientation. `Q` rotates the entire active area support. `L` retains the completed packet and opens the next cone.

The package records this exact face/area cadence from `L15` through `L45` in `results/first_packet_area_oscillation.csv`.

---

# 5. Native chiral operator from `B` and the opposed charts

The engine contains two opposed chart presentations:

\[
\Omega^+=\text{identity order},
\qquad
\Omega^-=\text{reversed order}.
\]

A `B` refinement maps an `n`-point active vector to an `(n+1)`-point vector. For the runtime insertion ratio

\[
c=\frac{u}{u+v},
\qquad 0<c<1,
\]

define the exact refinement matrix `S_n(c)` by

\[
S_ne_0=e_0,
\]

\[
S_ne_1=ce_1+e_2,
\]

\[
S_ne_j=e_{j+1},
\qquad j\ge2.
\]

Let `R_n` be index reversal. There are two lawful paths from the plus chart before refinement to the minus chart after refinement:

\[
R_{n+1}S_n(c),
\qquad
S_n(c)R_n.
\]

Their exact mismatch is

\[
D_n(c)
:=
R_{n+1}S_n(c)-S_n(c)R_n.
\]

This operator was not selected from a known fermion model. It is the commutation defect of two structures already carried by the runtime: balanced refinement and opposed chart order.

## 5.1 Exact kernel and index

The two terminal pole vectors satisfy

\[
D_ne_0=0,
\qquad
D_ne_{n-1}=0.
\]

On the `n-2` interior coordinates,

\[
D_n^{\mathsf T}D_n
=
\begin{pmatrix}
1+(1-c)^2 & -1 & & \\
-1&2&-1&\\
&\ddots&\ddots&\ddots\\
&&-1&1+(1-c)^2
\end{pmatrix}.
\]

For an interior vector `x`,

\[
x^{\mathsf T}D_n^{\mathsf T}D_nx
=
\sum_j(x_j-x_{j+1})^2
+
(1-c)^2(x_1^2+x_{n-2}^2).
\]

Because every runtime ratio satisfies `c<1`, this form is positive definite. Therefore

\[
\operatorname{rank}D_n=n-2.
\]

The source and target kernels have dimensions

\[
\dim\ker D_n=2,
\]

\[
\dim\ker D_n^{\mathsf T}
=(n+1)-(n-2)=3.
\]

Thus every nontrivial `B` refinement has the exact net index

\[
\boxed{
\dim\ker D_n^{\mathsf T}-\dim\ker D_n=1.
}
\]

The paired pole modes occur on both sides. The dimension increase introduced by `B` leaves one unpaired mode.

## 5.2 Exact chiral grading

The engine already supplies the two chart sectors, so the self-adjoint lift is canonical:

\[
\mathcal D_n
=
\begin{pmatrix}
0&D_n^{\mathsf T}\\
D_n&0
\end{pmatrix}.
\]

The plus/minus grading is

\[
\Gamma_n
=
\begin{pmatrix}
I_n&0\\
0&-I_{n+1}
\end{pmatrix}.
\]

Then

\[
\boxed{
\{\Gamma_n,\mathcal D_n\}=0
}
\]

exactly, and the graded zero-mode imbalance has magnitude one.

This is the first operator in the program whose chirality follows directly from the actual `B` map and actual opposed chart maps, without supplying gamma matrices or a Wilson kernel.

## 5.3 `U(1)` covariance and the closing gap

`Q` rotates the Gaussian value plane and does not act on point order. Consequently its real generator commutes with the chart-refinement operator:

\[
[\mathcal D_n,Q]=0
\]

exactly.

The native chiral mode therefore lies in a `U(1)`-covariant kinetic system.

Across 264 runtime `B` events, the smallest nonzero singular value decreases approximately as

\[
\sigma_{\min}(D_n)\propto n^{-0.959}.
\]

The exponent is approaching the discrete first-derivative law `1/n`; the spectrum is not developing a fixed mass gap as refinement deepens.

The package therefore finds, directly in the engine maps,

\[
\boxed{
\text{graded chirality}
+
\text{index }1
+
U(1)\text{ covariance}
+
\text{gapless refinement scaling}.
}
\]

This is the native mathematical core that the earlier CF08 compatibility operator was detecting.

---

# 6. Endpoint-phase degeneracy and the non-Abelian tower

After each `L`, take the distinguished terminal endpoint of every completed layer. The exact sequence is

\[
+i,
-i,
-i,
-i,
\ldots
\]

Define the Hermitian endpoint-orientation operator

\[
S_m=-i\,\operatorname{diag}(z_0,\ldots,z_{m-1})
=
\operatorname{diag}(1,-1,\ldots,-1)
\]

on the `m` completed endpoint modes.

The unitary commutant of `S_m` is

\[
U(1)\times U(m-1).
\]

Removing the common overall phase leaves

\[
\mathfrak u(1)\oplus\mathfrak{su}(m-1).
\]

The package constructs a generalized Gell-Mann basis algorithmically from the repeated eigenspace and verifies commutator closure.

| handoff | repeated `-i` modes | traceless generators | algebra size recognized |
|---:|---:|---:|---|
| `L45` | 1 | 0 | abelian distinction only |
| `L103` | 2 | 3 | `su(2)` |
| `L220` | 3 | 8 | `su(3)` |
| `L455` | 4 | 15 | `su(4)` |

The maximum measured closure residual is

\[
1.16\times10^{-15}.
\]

## 6.1 The forced singleton/triplet generator

At `L220`, any Hermitian generator that

1. commutes with the full `SU(3)` action on the repeated block,
2. is constant on that block,
3. is traceless,

must be proportional to

\[
\operatorname{diag}(-3,1,1,1).
\]

Normalizing the singleton to `-1` gives

\[
\boxed{
\operatorname{diag}\!\left(-1,\frac13,\frac13,\frac13\right).
}
\]

The one-versus-three rational charge split is therefore already present in the endpoint-mode quotient at the fourth completed layer.

The next search must determine whether this quotient acts on the native chiral index-one mode and whether the threefold sector develops the CF17 confined support law. Those are dynamical questions; the degeneracy algebra and fractional central generator are now exact runtime consequences.

---

# 7. What this establishes

The engine itself now supplies the following chain:

\[
\boxed{
\begin{aligned}
Q &: \text{compact }U(1)\text{ phase isometry},\\
L &: \text{contractible two-dimensional area/gauge cone},\\
B\text{ vs. chart reversal} &: \text{graded index-one Dirac-like operator},\\
L103 &: \text{twofold endpoint degeneracy and }\mathfrak{su}(2),\\
L220 &: \text{threefold endpoint degeneracy and }\mathfrak{su}(3),\\
L455 &: \text{fourfold endpoint degeneracy and }\mathfrak{su}(4).
\end{aligned}
}
\]

This is no longer only the statement that engine geometry can be passed through familiar physical operators. The first-L chain complex, the chiral `B`/chart operator, and the endpoint commutant algebras are computed from the primitive transition maps and retained state themselves.

---

# 8. Immediate next experiment

The next package should combine these three native surfaces without adding a target particle model:

1. **Representation action.** Project the `L220` endpoint `U(1)\oplus SU(3)` generators onto the index-one zero-mode bundle of the native `B`/chart operator. Determine whether the unpaired mode is a singleton, triplet, or decomposes across both.

2. **Independent-factor test.** Determine whether the `L103` `SU(2)` and `L220` `SU(3)` actions survive as commuting retained factors, or whether they are only nested subgroups of one growing endpoint block. This decides whether the runtime has produced an electroweak-times-colour structure or a single unification tower.

3. **Native confinement test.** Separate two compensating triplet burdens using only relation support and continued `B/Q/L` evolution. Measure whether the selected support becomes a connected bounded-width filament and whether its retained cost grows linearly with separation, as required by CF17.

4. **Charge reconstruction.** Combine the compact `Q` weight with the unique `L220` central generator and any independent `L103` isospin generator. Enumerate the resulting native charge spectrum before comparing it with electron, neutrino, and quark charges.

That is the direct route from the operator emergence found here to native leptons, colour, baryons, and the first elemental structures.

---

# 9. Package contents

- `source/native_emergence_search.py`: exact recurrence and operator analysis.
- `results/first_L_chain_complex.json`: exact boundary ranks and homology.
- `results/L_event_geometry.csv`: geometry counts through `L455`.
- `results/first_packet_area_oscillation.csv`: `Q`-driven face/area cadence.
- `results/b_chart_defect_spectrum.csv`: all 264 nontrivial `B` events.
- `results/endpoint_symmetry_tower.csv`: degeneracy and generator counts.
- `results/operator_algebra.json`: exact primitive operator identities.
- `results/gate_matrix.json`: six research gates.
- `figures/`: six standalone figures.
- `tests/`: seven independent tests.
- `evidence/`: engine and CF source hashes plus OI-7.5 target validation.
