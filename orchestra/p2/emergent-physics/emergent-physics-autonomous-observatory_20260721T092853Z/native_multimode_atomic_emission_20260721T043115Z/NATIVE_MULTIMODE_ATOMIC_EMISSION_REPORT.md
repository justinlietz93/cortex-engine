# Native Multimode Atomic Emission Under Retained B/Q/L Custody

## Executive result

This stage continues directly from the accepted native atomic absorption/emission result. The constructive inputs are all generated or forced within the established Phase Calculus chain:

- the exact domain-16 `B/Q/L` curvature-source envelope;
- the native massless `U(1)` relation geometry;
- the retained `uud^+ + e^-` radial atom;
- four generated `p_z` atomic lines above the generated `1s` ground;
- the native charge-current dipoles between those lines and `1s`;
- exact `L` retention of the complete relation state.

The atom begins in its generated `2p_z` state with zero incoming packet occupation. Sixty-four exact harmonics of the domain-16 packet family are retained simultaneously. By the exact domain-16 `L` handoff, the field sector carries

\[
\boxed{P_{\mathrm{field}}(L)=0.9986093079469734}.
\]

The first peak in the retained trajectory occurs at

\[
\boxed{t=393750\ Q},
\]

which is `535 Q` advances after the exact domain-16 handoff, with

\[
\boxed{P_{\mathrm{field}}=0.9986573812233767}.
\]

The emitted spectrum selects harmonic `25` as its largest mode. Its spectral centroid is

\[
\bar\omega=0.00039919241967858375,
\]

only

\[
2.548057230958691\times10^{-7}
\]

above the generated `1s→2p` gap.

All `11/11` research gates and `8/8` package tests pass.

---

## 1. Exact constructive custody

### 1.1 Domain-16 packet family

The package reconstructs the exact lifted-object recurrence from the initial state through the domain-16 `L` event. The generated handoff indices are

\[
15,45,103,220,455,923,1860,3735,7483,14980,29974,59962,
119938,239889,479792,959598,1919210.
\]

Domain 16 contains

\[
N_Q=6\cdot2^{16}-1=393215
\]

quarter-turn advances. The reconstructed source envelope is byte-identical to the accepted atomic package:

```text
b5dd34b21d8a989ebef29c229cd8f470fd6adbec7075d9c8b1904df65bf32cd5
```

The exact integer recurrence reaches Fibonacci-index bit lengths

```text
u: 786426 bits
v: 786427 bits
```

at the domain-16 handoff.

### 1.2 Native atomic basis

The accepted radial quotient supplies the ground energy

\[
E_{1s}=-0.0005319169801259247.
\]

The retained `p_z` basis used here has gaps and dipoles

| State | Gap from `1s` | Native `z` dipole |
|---|---:|---:|
| `2p_z` | `0.0003989376139554879` | `50.35488366261283` |
| `3p_z` | `0.0004729220329082391` | `-20.331447982003148` |
| `4p_z` | `0.0005048603111535185` | `16.04506072125598` |
| `5p_z` | `0.0005434412549215872` | `-16.867561920045127` |

The `2p_z` values reproduce the accepted atomic line within the declared numerical thresholds.

---

## 2. Generated multimode exchange block

For each exact domain-16 harmonic `n`, the packet geometry supplies

\[
\omega_n=\frac{2\pi n}{N_Q},
\qquad
\mathcal E_n=\frac{2}{N_Q}\left|\widehat{F}_n\right|,
\qquad
\varphi_n=\arg\widehat{F}_n,
\]

where `F` is the generated source envelope.

The accepted native `U(1)` charge-current operator supplies the projected entries

\[
g_{jn}=\mathcal E_n d_j e^{-i\varphi_n}.
\]

In the retained one-excitation basis

\[
\{|p_{j,z};0\rangle\}_{j=2}^{5}
\cup
\{|1s;1_n\rangle\}_{n=1}^{64},
\]

the matrix representation of that already-established operator is

\[
H_{\mathrm{ret}}
=
\sum_j \Delta_j |p_{j,z};0\rangle\langle p_{j,z};0|
+
\sum_n \omega_n |1s;1_n\rangle\langle1s;1_n|
+
\sum_{j,n}
\left(
 g_{jn}|p_{j,z};0\rangle\langle1s;1_n|
+
\overline{g}_{jn}|1s;1_n\rangle\langle p_{j,z};0|
\right).
\]

Every diagonal and off-diagonal entry is fixed by the generated atom, generated packet envelope, generated phase, and accepted charge-current readout.

The initial retained state is

\[
|\Psi(0)\rangle=|2p_z;0\rangle.
\]

Thus the initial incoming packet occupation is exactly zero.

---

## 3. Multimode packet production

At the exact domain-16 `L` handoff,

\[
P_{\mathrm{field}}(L)=0.9986093079469734,
\]

\[
P_{2p_z}(L)=7.114955885757013\times10^{-5},
\]

and the other retained `p_z` states carry

\[
P_{\mathrm{other}\ p}(L)=0.001319542494167703.
\]

The atom therefore transfers essentially its complete one-excitation burden into the generated packet family by the exact retained handoff.

The retained continuation reaches a slightly larger first maximum at

\[
t=393750\ Q=L+535\ Q,
\]

with

\[
P_{\mathrm{field}}=0.9986573812233767.
\]

The trajectory also contains later packet maxima:

| Rank | `Q` advance | Relative to `L` | Packet probability |
|---:|---:|---:|---:|
| 1 | `393750` | `535` | `0.9986573812233767` |
| 2 | `890250` | `497035` | `0.9922850330117999` |
| 3 | `1420250` | `1027035` | `0.9955921473560839` |
| 4 | `1983750` | `1590535` | `0.9950336193164776` |

These repeated maxima are consequences of continued exact custody of the complete multimode state.

---

## 4. Emitted spectral structure

Harmonic `25` is the largest emitted mode at `L`:

\[
P_{25}(L)=0.4672248400726544.
\]

Its frequency is

\[
\omega_{25}=0.00039947517942980217,
\]

and its generated coupling to the `2p_z` line is

\[
g_{2p,25}=7.204663681393554\times10^{-6}.
\]

The complete 64-mode distribution has centroid

\[
\bar\omega=0.00039919241967858375
\]

and width

\[
\sigma_\omega=5.6034071024326915\times10^{-5}.
\]

The centroid tracks the generated atomic line:

\[
\bar\omega-\Delta_{1s\to2p}
=2.548057230958691\times10^{-7}.
\]

The atom therefore selects the native packet family around its own generated transition frequency.

---

## 5. Basis enlargement and native selection structure

### 5.1 Generated harmonic windows

The packet probability at `L` remains near-complete as the retained native harmonic window expands:

| Harmonics | Count | Packet probability at `L` |
|---|---:|---:|
| `23–27` | 5 | `0.9588699456607288` |
| `20–30` | 11 | `0.98901594803189` |
| `16–34` | 19 | `0.9961290668621109` |
| `8–42` | 35 | `0.9985729405268725` |
| `1–64` | 64 | `0.9986093079469734` |

### 5.2 Generated atomic basis

The same packet family was evaluated while retaining one through four generated `p_z` states. The field probability at `L` converges through

\[
0.9998377311,
0.9991695730,
0.9988430142,
0.9986093079.
\]

The multimode emission remains the dominant custody channel as the native atomic basis grows.

### 5.3 Polarization and parity

The exact angular audit gives

\[
\langle s|z|s\rangle=0,
\qquad
\langle p_z|x|s\rangle=0,
\qquad
\langle p_z|z|s\rangle=\frac{1}{\sqrt3}.
\]

The generated interface-normal axis therefore resolves the `p_z` transition while the orthogonal polarization and same-parity channels remain exactly separated.

---

## 6. Conservation

Across the autonomous retained multimode trajectory:

- maximum norm residual: `3.22×10^-15`;
- maximum energy residual: `1.95×10^-18`.

The excitation burden is carried between the atom and generated packet modes while the complete retained state remains normalized and energy-preserving.

---

## 7. Validation package

The package contains:

- `11/11` passing research gates;
- `8/8` passing unit and package tests;
- a SymPy audit of Hermiticity, the one-mode exchange identity, parity, and polarization;
- a Lean 4 theorem surface for the finite algebraic custody statements;
- an executed seven-claim notebook;
- one figure, numerical results, thresholds, and `PASS` in every notebook claim cell;
- eight standalone figures under `figures/`;
- exact source-envelope hash custody;
- a fresh-extraction reproduction record;
- a complete SHA-256 manifest.

External mathematics is used on the validation surface to verify the algebra and residuals of structures already generated or forced by the Phase Calculus chain.

---

## 8. New accepted observation

The preserved one-packet atomic cycle extends to a generated multimode result:

\[
\boxed{
|2p_z;0\rangle
\xrightarrow{\text{native }U(1)\text{ relation custody}}
\sum_{n=1}^{64} c_n|1s;1_n\rangle
}
\]

with

\[
\boxed{\sum_{n=1}^{64}|c_n(L)|^2=0.9986093079469734.}
\]

This is the first retained multimode spontaneous-emission observation of the native atom: the excited atom begins with zero incoming packet occupation and populates the exact field modes generated by the lifted object.

---

## 9. Direct continuation

The next stage retains the complete radial atom, the generated polarization sectors, and a larger exact packet family across multiple `L` handoffs. That surface can measure line-shape stabilization, recoil sharing, fine and hyperfine splitting, polarization-resolved angular momentum transfer, and repeated atom-field exchange while preserving complete baryon, electron, relation, and packet custody.
