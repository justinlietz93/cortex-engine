# Four Pre-Deep-Run Closure Checks

## Result

All four requested checks pass. The package records 18 passing physics gates and 12 passing package/result tests.

The exact Orthad trajectory and the CF-derived physical readouts now close the local field, charge, electroweak-mass, fermionic-exchange, and photon-interaction chain needed before deep runs.

| Check | Result | Direct meaning |
|---|---:|---|
| Maxwell transport through `L` | PASS | `Q` exchanges electric and magnetic components exactly; `L` retains the complete field energy without loss. |
| `L45` wall charge and Coulomb field | PASS | The localized wall mode has electromagnetic charge `-1` and sources a massless `1/r` field. |
| CF16 charge and normal-mode mass split | PASS | `L103` supplies the first same-chirality two-mode host; the normal interface mode gives mass to the charged branch while the neutral branch remains massless. |
| Fermion exchange and photon event | PASS | Two wall modes acquire the fermionic minus sign; the charged wall mode absorbs and emits the generated light field with reciprocal probability and conserved energy. |

No primitive tick count is interpreted as physical time. Ordering uses causal indices; oscillation and interaction durations use internal `Q` phase.

## Runtime anchor

The study retains the validated OI-7.5 engine anchor:

```text
first L indices: 15, 45, 103
extended exact recurrence L: 220
OI-7.5 fingerprint: d5ffc5daffb55e5e629667195da572e1877052b5edc4b6f9d7d20cc6389659f1
```

The Acer validation transcript included in `evidence/` records the pinned Rust 1.77 target passing formatting, strict Clippy, all Rust targets, doctests, the release first-`L` probe, and the exact fingerprint gate.

---

# Check 1 - Maxwell transport and exact `L` handoff

## `Q` is the native electric/magnetic rotation

Write the field components over internal phase `theta` as

\[
E(\theta)=E_0\cos\theta-B_0\sin\theta,
\qquad
B(\theta)=E_0\sin\theta+B_0\cos\theta.
\]

The symbolic test gives

\[
\frac{dE}{d\theta}+B=0,
\qquad
\frac{dB}{d\theta}-E=0,
\qquad
\frac{d}{d\theta}(E^2+B^2)=0
\]

with exact residual zero in all three identities.

Across every tested `Q` transition, the quadratic field energy drift is exactly zero. This means `Q` is not merely a phase label. It is the reversible Maxwell rotation of the interface field.

## First-`L` Bianchi closure

The first `L` creates 65 nonzero oriented triangle cells. Their weighted boundary current has exact vertex divergence zero:

\[
\partial_1\partial_2=0.
\]

This is the discrete Bianchi closure of the first area field.

## `L` retains the field without dissipating it

At `L45`, `L103`, and `L220`:

- every old relation is byte-exact after the handoff;
- total old relation energy before and after `L` is exactly identical;
- cross-interface packet energy before `L` equals retained packet energy after `L` exactly.

| `L` causal index | Completed domain | Old relations retained | Energy drift |
|---:|---:|---:|---:|
| 45 | 1 | 465 | exactly 0 |
| 103 | 2 | 2,211 | exactly 0 |
| 220 | 3 | larger exact retained field | exactly 0 |

The layer-normal quadratic energy flow is positive at every handoff. At the first two handoffs it is approximately

\[
44.27780282096495,
\qquad
125.13471294580711.
\]

### Check 1 conclusion

\[
\boxed{
Q=\text{source-free Maxwell field rotation},
\qquad
L=\text{lossless causal field handoff and retention}.
}
\]

---

# Check 2 - `L45` wall charge and Coulomb field

The `L45` half-turn wall was passed through the same CF08 Wilson/domain-wall readout used in the first-`L` cascade.

The localized mode has

\[
E_{\rm wall}=-7.1923261617\times10^{-17},
\qquad
\langle\gamma_5\rangle=-0.9999999999999988.
\]

Under the native quarter-turn action

\[
U_Q=i\gamma_5,
\]

its phase is `-i`, giving

\[
\boxed{Q_{\rm em}=-1}.
\]

The charge variance is at numerical zero, so this is an eigencharge rather than an average over mixed charge sectors.

## Gauge coupling

The charged wall envelope was coupled to the CF09 overlap-link field. A random local rephasing produced

```text
gauge covariance residual: 4.16e-17
gauge action residual:     1.11e-16
```

The coupling therefore transforms exactly as a charge `-1` field under the emergent `U(1)` connection.

## Static field

The measured wall charge was inserted into the CF09 lattice Gauss operator on a `65^3` periodic grid.

```text
Poisson residual:       5.55e-16
Coulomb 1/r fit R^2:    0.9977863552
Yukawa fitted mass:     7.28e-7
Coulomb amplitude:     -0.0719112051
```

The Yukawa fit drives its mass parameter to zero and does not justify its extra parameter. The wall mode therefore sources the massless static field expected from the CF09 photon sector.

### Check 2 conclusion

\[
\boxed{
\text{The first `L45` wall fermion is the negative-unit electromagnetic branch and produces a Coulomb field.}
}
\]

---

# Check 3 - CF16 charge decomposition and interface-normal mass

## When the weak pair becomes available

The first electron-like wall mode exists at `L45`. The first retained host containing two same-chirality, nearly orthogonal modes appears at `L103`.

At `L103`, domains `D1` and `D2` both terminate at `-i`:

```text
normalized overlap:       2.053e-7
relative norm splitting:  1.561e-5
```

At `L220`, the next pair `D2|D3` closes much more sharply:

```text
normalized overlap:       2.349e-15
relative norm splitting:  4.673e-13
```

This gives the native two-mode left-handed host required by CF16.

## Charge split

Applying the CF16 operator

\[
Q_{\rm em}=T_3+\frac{Y}{2}
\]

with the inherited left-doublet hypercharge gives

\[
\boxed{(Q_\nu,Q_e)=(0,-1)}.
\]

## Normal interface mode

In the basis

\[
(\nu_L,e_L,e_R),
\]

one interface-normal scalar couples the two charged sectors and leaves the neutral sector untouched:

\[
M_{\rm matter}=
\begin{pmatrix}
0&0&0\\
0&0&m\\
0&m&0
\end{pmatrix}.
\]

Its exact normalized eigenvalues are

\[
\boxed{(-m,0,+m)}.
\]

The zero eigenvector is exactly the neutral mode. The mass operator commutes with electromagnetic charge, so the normal mode does not mix charged and neutral sectors.

The CF16 neutral gauge matrix with the exact `113:34` split has eigenvalues

\[
\boxed{0,147},
\]

and reproduces

\[
\sin^2\theta_{\rm EW}=\frac{34}{147}=0.2312925170,
\qquad
\frac{m_W}{m_Z}=0.8767596495.
\]

The zero mode is the photon direction. The massive orthogonal mode is the `Z` direction.

### Check 3 conclusion

\[
\boxed{
L45=\text{first charged chiral wall mode},
\quad
L103=\text{first weak two-mode host},
\quad
\text{normal interface mode}=\text{electron mass split with a neutral zero branch}.
}
\]

---

# Check 4 - Fermionic exchange and the first photon event

## Exchange statistics

Two orthogonal wall modes were combined in the exterior state

\[
|u\wedge v\rangle=
\frac{|u\rangle|v\rangle-|v\rangle|u\rangle}{\sqrt2}.
\]

Under exchange,

\[
\langle u\wedge v|P_{12}|u\wedge v\rangle
=-0.9999999999999998.
\]

For two copies of the same mode,

\[
|u\wedge u\rangle=0
\]

exactly.

The effective wall-spinor sector therefore obeys the fermionic minus sign and Pauli exclusion.

## Light coupling to the wall mode

The wall mode has a nonzero normal-current matrix element into the first positive bulk state:

\[
|\langle b|J_\perp|w\rangle|^2
=0.3315446627.
\]

The transition gap is

\[
\Delta E=0.9999999999999997.
\]

The actual `B -> Q` source envelopes from domains 1 through 4 were Fourier decomposed and coupled to this current.

### Earliest packet

The domain-1 packet already produces a nonzero event:

```text
harmonic:                       2
angular frequency:              1.1423973286
maximum absorption probability: 0.1241371939
maximum emission probability:   0.1241371939
```

### Strongest measured packet in the small-scale sweep

The domain-4 packet contains a near-resonant fifteenth harmonic:

```text
angular frequency:              0.9920818906
transition gap:                 1.0000000000
detuning:                      -0.0079181094
maximum absorption probability: 0.4122712226
maximum emission probability:   0.4122712226
```

The direct two-state unitary evolution gives equal absorption and emission probabilities to numerical precision, with energy drift

\[
2.60\times10^{-18}.
\]

The neutral branch remains dark:

\[
P_{\nu\to b}=0.
\]

The reported peak phase duration is an internal Rabi phase duration, not primitive-tick time and not calibrated seconds.

### Check 4 conclusion

\[
\boxed{
\text{The wall sector is fermionic, and the generated photon field can be absorbed and re-emitted by its charged mode.}
}
\]

---

# Combined result

The local emergence chain is now executable from end to end:

\[
\boxed{
\begin{aligned}
L15 &: \text{opens the electromagnetic/area interface},\\
B\wedge Q &: \text{creates the light field},\\
L45 &: \text{locks the first charged chiral wall fermion},\\
L103 &: \text{opens the first weak two-mode matter host},\\
\text{normal interface mode} &: \text{creates charged mass while preserving the neutral branch},\\
\text{exterior product} &: \text{gives fermionic exchange},\\
\text{CF09 coupling} &: \text{gives Coulomb response and photon absorption/emission}.
\end{aligned}
}
\]

The four local gates are closed. The next stage can use long trajectories rather than new microscopic assumptions: many-packet propagation, multiple wall modes, repeated absorption/emission, charge transport, scattering, bound-state formation, hydrodynamic limits, and gravitational backreaction.

## Evidence classification

The package keeps the evidence surfaces explicit:

- **Exact Orthad/Phase Calculus:** recurrence, `L` indices, relation retention, field-energy handoff, `Q` rotation, first-`L` Bianchi closure, source envelopes, same-chirality host geometry.
- **CF-derived readouts of the same object:** CF08 wall operator, CF09 gauge links and Gauss field, CF16 charge/mass operators, exterior-product exchange sector, and the coupled photon transition.

These are not separate theories. They are the exact and smooth/effective resolutions of the same lifted construction.

## Reproduction

Run:

```bash
./REPRODUCE.sh
```

The script regenerates all machine-readable results and figures, then runs the gate tests.
