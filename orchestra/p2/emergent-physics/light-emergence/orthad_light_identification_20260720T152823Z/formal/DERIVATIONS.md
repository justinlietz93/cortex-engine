# Exact derivations used by the light study

## QGT of one retained/active interface

Let `O` be the completed stack, let `S=<O|O>`, and let the active profile be a real vector `a(c)` with norm `W=<a|a>`. Define

`Psi = (O direct-sum exp(i phi) a) / sqrt(N)`, where `N=S+W`.

For one active refinement coordinate `c_j`, direct differentiation gives

`g_jj = 1/N - c_j^2/N^2`,

`g_phiphi = S W/N^2`,

`g_jphi = 0`,

`Im Q_jphi = c_j S/N^2`,

`Omega_jphi = -2 c_j S/N^2` under the OI-7 sign convention.

Thus the refinement and phase directions are metrically orthogonal while carrying nonzero antisymmetric curvature.

## Exact Bianchi closure

For multiple active coordinates `c_j`,

`F_jphi = -2 S c_j/N^2`, with `N=S+1+sum c_l^2`.

Then

`partial_k F_jphi = -2S[delta_jk/N^2 - 4 c_j c_k/N^3]`,

which is symmetric under `j <-> k`. Therefore

`partial_k F_jphi - partial_j F_kphi = 0`

exactly.

## Exact coherent cross-front

For a cross relation `C_oa=a-o`, a Q rotation gives

`C'_oa=ia-o`.

Therefore

`Delta C_oa=(i-1)a`.

It is independent of `o`, so the complete matrix is an outer product of the completed-point all-ones vector with the active displacement vector. Its complex rank is one.

## Native infrared branch

The engine has `6*2^d` phase positions in domain `d`, and completion occurs after

`N_Q(d)=6*2^d-1`

Q advances. With dyadic scale readout `k_d=2^-d` and handoff frequency `omega_d=1/N_Q(d)`,

`omega_d=k_d/(6-k_d)`.

The Taylor series at `k=0` is

`omega=k/6+k^2/36+O(k^3)`.

Hence the branch is gapless and its infrared speed is `1/6` in native scale-per-phase units.

## Radiative dilution

At a fixed first-cell active amplitude `c`, with retained norm `R=S` and active norm `W`,

`|F|=2Rc/(R+W)^2`.

Therefore

`|F|=2c/R+O(R^-2)`

and

`F^2=4c^2/R^2+O(R^-3)`.
