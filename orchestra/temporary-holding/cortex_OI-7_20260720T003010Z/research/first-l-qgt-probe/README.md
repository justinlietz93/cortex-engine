# First-L geometry and QGT relation-field probe

This is a read-only research surface over the accepted OI-6 Orthad recurrence.
It does not add a world mapping, select a primitive, inject a frame clock, assign
screen coordinates, or declare any engine value to be light or a particle.

The probe asks a narrower question:

> What changes in the exact primary relation field when the first `L` retains a
> completed layer and opens a new active layer, and does the resulting field
> carry a measurable projective/QGT transition?

`causal_index` means committed dependency order only. It is not physical time.
Time remains a downstream relative, causally driven readout problem.

## Measurement surface

For every committed state, the probe constructs the exact directed relation
field from the implemented hierarchy:

- within each layer, `p_s - p_r` for `r < s`;
- between distinct layers, `p_b - p_a` for both directed products
  `D_a × D_b` and `D_b × D_a`.

No external lattice is introduced. Relation labels are retained so that two
successive fields are compared only when they have the same exact relation
basis.

The package measures:

1. relation-field covariance rank and exact nonzero triangle witnesses;
2. normalized projective fidelity between causally adjacent relation fields;
3. the residual left after the best whole-field phase alignment;
4. residual burden split across completed, active, and cross-layer relations;
5. residual inverse-participation ratio and effective support;
6. the exact two-coordinate first-L layer embedding
   `Ψ(c,φ) = normalize(O ⊕ exp(iφ)(0,c,1))`; and
7. singular modes of the first post-L cross-interface response.

The two-coordinate embedding is explicitly a candidate observation map. It is
measured and falsifiable, but it is not silently promoted to the unique CF00
quotient projector.

## Main result from the executed exact oracle

The accepted recurrence reaches the first `L` at causal transition 15.

| Quantity | Before first `L` | At first `L` |
|---|---:|---:|
| points | 11 | 13 |
| exact relation entries | 55 | 100 |
| relation covariance rank | 1 | 2 |
| nonzero point triangles | 0 | 65 |
| maximum absolute doubled area | 0 | 1 |

The exact witness is the cross-layer triangle `(0, i, 1)`, whose doubled
oriented area has magnitude `1`.

Every comparable pre-L `Q` has projective chordal distance below `1e-12`; the
phase-aligned residual is exactly zero in the independent exact model. The
first comparable post-L `Q`, transition `16 → 17`, gives:

```text
fidelity                         0.41218418597040296
projective chordal distance      0.587815814029597
phase-aligned residual ratio     0.3627055224780667
cross-layer residual fraction    0.6354837366786303
residual effective support       34.70638091051374 relations
```

The completed-to-active residual matrix is numerically rank two, but strongly
coherent: its leading singular mode carries `0.9412543259007439` of residual
energy and the second carries `0.05874567409925614`.

For the exact first post-L insertion `c = 55/144`, the declared layer embedding
gives:

```text
old-layer norm squared           1.2829553847103135
QGT g_cc                         0.38699085670367994
QGT g_φφ                         0.24920374465801415
QGT det(g)                       0.09643957063897
Berry/symplectic Ω_cφ           -0.16612883781755583
```

SymPy retains these as exact rationals and verifies positive metric entries,
positive metric determinant, antisymmetry, and nonzero mixed curvature.

A further finding is that rank two is not monotone after `L`. The active layer
continues rotating relative to completed layers, so the visible relation field
repeatedly opens into rank two and returns to rank one when the active and
completed layer values become collinear. The retained state remains
projectively nontrivial across those transitions. This is a measured
phase-relative geometry cycle, not a fixed manifold imposed from outside.

## What this establishes

- The first `L` is an exact noncollinearity transition in the implemented
  directed relation field.
- Before `L`, `Q` acts as whole-field projective phase on every comparable
  relation basis.
- After `L`, `Q` is no longer removable as one whole-field phase.
- Most of the first post-L `Q` residual is carried across the completed/active
  interface.
- The declared first-L refinement/relative-phase family has a positive metric
  and nonzero antisymmetric curvature.

## What is not yet established

- No signal is declared to be light.
- No finite-speed dispersion relation, transversality law, or long-range
  response has been measured yet.
- Residual localization is not a particle identity, worldline, or scattering
  law.
- Causal transition count is not identified with physical time.

The next optical experiment can now begin from an actual measured curvature
candidate instead of assigning a palette to `B`, `Q`, or `L`.

## Files

- `exact_oracle.py`: independent exact `Fraction` implementation matched to
  accepted OI-6 checkpoints through the third `L`.
- `../../orthad-engine/crates/orthad-core/examples/oi7_first_l_qgt_probe.rs`:
  actual-engine Rust probe using `LiftedState::tick` with no primitive input.
- `sympy_first_l_qgt.py`: exact first-L QGT algebra.
- `notebooks/first_l_qgt_probe.ipynb`: no-I/O, one-claim-per-cell notebook.
- `notebooks/first_l_qgt_probe.executed.ipynb`: pre-executed notebook.
- `lean/FirstLQGT.lean`: theorem-shaped finite algebraic companion.
- `results/`: exact tables, summaries, and test logs.
- `figures/`: individual PNG figures.

## Run

```bash
./RUN_ALL.sh
```

Run the actual engine probe directly with Rust 1.77 or newer:

```bash
cd ../../orthad-engine
cargo run --release -p orthad-core --example oi7_first_l_qgt_probe -- \
  103 ../research/first-l-qgt-probe/results/rust-engine
```

The delivery environment executed the independent exact oracle, seven unit
tests, SymPy checks, figure generation, and the notebook. It did not contain a
Rust or Lean toolchain, so the actual-engine Rust example and Lean file are
included for target execution and are not falsely reported as locally compiled.
