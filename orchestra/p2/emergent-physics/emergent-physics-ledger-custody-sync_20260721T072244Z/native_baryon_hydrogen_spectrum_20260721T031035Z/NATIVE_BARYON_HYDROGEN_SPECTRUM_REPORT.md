# Native baryon propagation and first hydrogen-like spectrum

## Result

This stage completes the next experiment named by the color-singlet package.

The already-derived color-singlet state is transported through the exact retained recurrence as a complete internal fiber, its relative motion is measured with the native Wilson graph kinetic operator and native color tension, and the resulting charge-`+1` `uud` state is placed into the same electromagnetic geometry as the charge-`-1` wall electron.

The result is:

1. a finite, propagating color-singlet `uud` baryon packet;
2. exact spin-`1/2` nucleon and spin-`3/2` Delta representation channels;
3. a same-unit baryon–electron reduced kinetic coefficient;
4. bound `1s`, `2s`, and `2p` hydrogen-like states;
5. a nonzero `2p → 1s` electric-dipole transition coupled to the previously measured native light branch.

All nine research gates pass. The Cortex Engine source remains untouched.

## 1. Native custody

No Standard Model Hamiltonian, fitted constituent masses, phenomenological confinement potential, external Coulomb constant, or target atomic spectrum was injected.

The package uses only structures already extracted from the engine and accepted in the cumulative history:

- the exact `B/Q/L` recurrence and its retained handoffs;
- the epsilon color singlet generated at the `1 ⊕ 3` color host;
- the native scalar unit-normal mass
  \[
  m_0=\frac{3}{\sqrt{130}}=0.2631174057921088\ldots;
  \]
- the native Wilson/ORS path dispersion
  \[
  E(k)^2=\sin^2 k+\bigl(m+1-\cos k\bigr)^2;
  \]
- the native color burden coefficient
  \[
  \sigma_C=\frac{4/3}{1-\varphi^{-4}}
  =1.5610938576665823\ldots;
  \]
- the unit-charge Green-function coefficient of the accepted native three-dimensional Gauss operator
  \[
  \alpha_{\mathrm{native}}=\frac{1}{4\pi};
  \]
- the previously measured light speed
  \[
  c_{\mathrm{native}}=\frac16
  \]
  per internal `Q` phase.

The analysis is external, read-only, and identity-fiber preserving. It does not alter the recurrence, Orthad, relation hierarchy, or Rust workspace.

## 2. Exact handoff of the complete baryon state

The first eight exact domain handoffs are recovered at causal indices

\[
15,\ 45,\ 103,\ 220,\ 455,\ 923,\ 1860,\ 3735.
\]

The internal baryon state is

\[
|B\rangle
=|\varepsilon_{abc}\rangle_{\mathrm{color}}
 \otimes |\chi\rangle_{\mathrm{spin\text{-}flavor}
 }
 \otimes |\psi\rangle_{\mathrm{relative}}.
\]

The recurrence acts on the packet support while the completed internal tensor is carried as an identity fiber. Across every tested handoff:

- epsilon-color fidelity: `1.0`;
- spin-flavor fidelity: `1.0`;
- total color-generator action: exactly zero numerically;
- color Casimir expectation: numerical zero.

The independent SymPy audit proves exactly that all eight total `SU(3)` generators annihilate the normalized epsilon tensor.

## 3. Native relative baryon Hamiltonian

For three quarks on one retained handoff path, translation is removed with relative coordinates

\[
r=x_1-x_3,\qquad s=x_2-x_3.
\]

Moving any one of the three quarks produces the six hexagonal relative hops

\[
(\pm1,0),\quad(0,\pm1),\quad(\pm1,\pm1).
\]

The native low-momentum Wilson curvature of one quark is

\[
\kappa_q=\frac{1+m_0}{2m_0}=2.40029237516523\ldots.
\]

The color burden is the outer span of the three positions,

\[
\ell(r,s)=\max(0,r,s)-\min(0,r,s).
\]

This gives the no-free-coefficient relative operator

\[
H_{\mathrm{rel}}
=\kappa_q\,\Delta_{\mathrm{hex}}
+\sigma_C\,\ell(r,s).
\]

Its converged ground state has

\[
E_{\mathrm{rel},0}=3.6264392741137,
\]

and therefore

\[
M_B=3m_0+E_{\mathrm{rel},0}
=4.415791491490028.
\]

Measured geometry of the packet:

- mean outer span: `1.4562994825587485`;
- RMS outer span: `1.7361380826797834`;
- coincident-position probability: `0.13081509500227512`;
- first excitation gap: `2.5070236720678922`;
- spatial `S₃` symmetry residual: `4.62 × 10⁻15`;
- final domain-enlargement energy spread: `1.29 × 10⁻11`.

This is the missing kinetic closure of the earlier static singlet result. Color tension alone had a flat coincident minimum. The native graph kinetic operator spreads the packet, while the color burden prevents unbounded separation. Their joint operator creates a finite baryon ground state.

## 4. Spin-flavor channels

Because the epsilon color tensor is antisymmetric and the ground spatial state is symmetric, the allowed ground spin-flavor state is symmetric. Exact projectors separate two channels:

### Nucleon channel

\[
S^2=I^2=\frac34,
\qquad S=I=\frac12.
\]

### Delta channel

\[
S^2=I^2=\frac{15}{4},
\qquad S=I=\frac32.
\]

For both proton-like and neutron-like flavor content:

- permutation-symmetry residual: `0`;
- normalization residual: at most `3.33 × 10⁻16`;
- nucleon–Delta overlap: `1.39 × 10⁻17`.

The current scalar, kinetic, and color-tension operator is spin-flavor blind. It therefore distinguishes the channels exactly by representation but gives them the same rest energy. This is the precise new boundary: a native spin-dependent relation-energy term is required before a nucleon–Delta mass splitting can occur.

## 5. Whole-baryon propagation

The complete internal packet is placed over the accepted native ORS/Wilson path operator. Its dispersion is

\[
E_B(k)
=\sqrt{\sin^2 k+\bigl(M_B+1-\cos k\bigr)^2}.
\]

Validation:

- direct periodic matrix spectrum versus the formula: `8.88 × 10⁻15` maximum residual;
- exact packet-shift residual: `0`;
- color fidelity: `1`;
- spin-flavor fidelity: `1`.

The baryon is therefore not merely a static charge assignment. It is a complete color-singlet packet with native handoff and dispersion.

## 6. Same-unit baryon–electron inertia

For the Wilson branch, the quadratic kinetic coefficient is

\[
\kappa(m)=\frac{1+m}{2m}.
\]

The electron and baryon coefficients are

\[
\kappa_e=2.40029237516523,
\qquad
\kappa_B=0.6132299840161348.
\]

Relative motion therefore carries

\[
\kappa_{\mathrm{rel}}=\kappa_e+\kappa_B
=3.0135223591813647,
\]

or equivalently the measured reduced kinetic mass

\[
\mu=\frac{1}{2\kappa_{\mathrm{rel}}}
=0.16591879548417454.
\]

With the native unit-charge Coulomb coefficient,

\[
V(r)=-\frac{\alpha_{\mathrm{native}}}{r},
\qquad
\alpha_{\mathrm{native}}=\frac1{4\pi},
\]

the native Bohr radius is

\[
a_0=\frac{1}{\mu\alpha_{\mathrm{native}}}
=75.73807764026205.
\]

## 7. First native hydrogen-like spectrum

The radial operator was solved independently for `l=0` and `l=1`. The analytic Coulomb energies are

\[
E_n=-\frac{\mu\alpha_{\mathrm{native}}^2}{2n^2}.
\]

| State | Analytic energy | Numerical energy | Relative error | Radial nodes |
|---|---:|---:|---:|---:|
| `1s` | `-5.253465233427355e-4` | `-5.253407994937694e-4` | `1.09e-5` | 0 |
| `2s` | `-1.313366308356839e-4` | `-1.313362730836958e-4` | `2.72e-6` | 1 |
| `2p` | `-1.313366308356839e-4` | `-1.313367500819852e-4` | `9.08e-7` | 0 |

The numerical `2s–2p` split is

\[
4.77\times10^{-10},
\]

consistent with the unsplit Coulomb spectrum at the grid tolerance.

The sign-reversed Coulomb negative control has lowest energy

\[
+4.5611273013770805\times10^{-5},
\]

so it does not bind. Binding is produced by the native opposite-charge geometry rather than by the finite radial box alone.

## 8. First radiative transition

The exact `2p → 1s` electric-dipole matrix element is

\[
\left|\langle 1s|z|2p,m=0\rangle\right|
=\frac{256a_0}{243\sqrt2}
=56.41998569187821\ldots.
\]

The numerical radial calculation gives

\[
56.42082010873452,
\]

with relative error

\[
1.48\times10^{-5}.
\]

The transition gap is

\[
\Delta E_{2p\to1s}
=3.940098925070516\times10^{-4}.
\]

Using the measured native photon branch,

\[
k_\gamma=\frac{\Delta E}{c_{\mathrm{native}}}
=0.0023640593550423097,
\]

and

\[
\lambda_\gamma=\frac{2\pi}{k_\gamma}
=2657.7950734520095.
\]

Thus the package contains both sides of the first line-emission channel: a nonzero atomic transition current and a compatible native gapless light mode.

## 9. What is now established

### Native engine-derived result

The accepted Cortex/Phase-Calculus structures now support, in one common native unit system:

\[
\boxed{
\text{propagating }uud\text{ color singlet}
+e^-\text{ wall mode}
\longrightarrow
1s,2s,2p\text{ bound spectrum}
\longrightarrow
2p\to1s+\gamma
}
\]

### Exact remaining boundary

The current operator set does not yet generate a spin-dependent baryon energy. The spin-`1/2` and spin-`3/2` states are exact, orthogonal representation channels, but remain mass-degenerate. Fine structure, hyperfine structure, recoil line shape, and multi-atom exchange are therefore downstream measurements, not silently inserted corrections.

## 10. Validation and artifacts

- research gates: `9/9 PASS`;
- independent pytest suite: `19/19 PASS`;
- independent SymPy exact audit: `PASS`;
- notebook: `8/8` code cells produce an inline figure and a numeric `PASS`;
- negative controls: `PASS`;
- top-level individual figures: `9`;
- Lean 4 theorem surface: supplied; local toolchain unavailable, so not claimed compiled;
- engine mutation: none.

The supplied executed notebook performs no file input or output inside its claim cells. Each claim is recomputed in memory and produces its own figure, threshold, numeric result, and `PASS/FAIL` line. The package reproducer verifies all eight stored output cells; `source/execute_notebook.py` remains available for direct interactive re-execution.
