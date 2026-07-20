# OI-7 first-L geometry and QGT experiment report

**Date:** 2026-07-19  
**Parent:** `cortex_OI-6_20260718T221744Z.zip`  
**Parent SHA-256:** `ad1f9d9b0c17b4e720d4546fab24c0aa6834142de66e3cc1de6640c41d16f770`  
**Scope:** read-only research probe; no production world admission

## Correction retained by this experiment

Causal transition index is dependency order only. The experiment does not
identify the primitive tick counter with physical time. Relative, causally
driven time remains a downstream readout question.

## Implementation

OI-7 preserves the accepted OI-6 engine and adds one nonproduction research
surface:

- an actual-engine Rust example that advances only through
  `LiftedState::tick(&mut workspace)` and supplies no primitive;
- an independent exact `Fraction` oracle matched to the accepted recurrence;
- exact relation-field, projective, residual, localization, and QGT tables;
- SymPy exact checks;
- a no-I/O pre-executed notebook with one claim per cell;
- a Lean 4 companion;
- eight individual figures; and
- a deterministic research manifest.

No production crate dependency, world policy, renderer, screen grid, external
clock, or physical label was added.

## Exact recurrence validation

The independent exact oracle passed seven recurrence/measurement tests, and three package-boundary tests also passed:

```text
test_accepted_prefix_and_first_l                         PASS
test_relation_counts_match_dual_directed_cross_structure PASS
test_first_l_rank_and_area_transition                    PASS
test_pre_l_q_is_projectively_vertical                    PASS
test_first_post_l_q_is_projectively_nontrivial           PASS
test_first_l_qgt_candidate_is_positive_and_curved        PASS
test_second_and_third_l_checkpoints                      PASS
test_actual_engine_probe_cannot_choose_a_primitive       PASS
test_notebook_has_no_file_or_network_io                  PASS
test_generated_summary_refuses_light_and_particle_labels PASS
```

It reproduces:

- first `L` at transition 15;
- `BQQBBBQBQBBQBBL` through the first `L`;
- first-L state `A=1`, `q=(55,89)`, five quarter turns, `k=0`, `j=7`;
- completed/active point counts `11/2` at transition 15;
- completed/active point counts `11/20/2` at the second `L`;
- completed/active point counts `11/20/36/2` at the third `L`; and
- the accepted 64-primitive prefix.

## First-L geometry result

Immediately before the first `L`, the implemented relation field contains 55
within-layer relations and has covariance rank one. At the first `L`, it
contains 100 exact entries when both directed cross-layer products are
retained. The two covariance eigenvalues are

```text
0.24290125554801784
0.12457449382698578
```

so the measured relation field is rank two. It contains 65 nonzero point
triangles. The exact witness `(0,i,1)` has doubled oriented area of magnitude
`1`.

The relation geometry then cycles rather than remaining permanently rank two.
Relative quarter turns can align the active layer with a completed layer,
returning the visible relation values to rank one, and later rotate it back into
rank two. This is a phase-relative opening and closing of visible geometry
while the retained hierarchy remains present.

## Projective transition result

All comparable pre-L `Q` transitions satisfy

```text
maximum projective chordal distance = 4.440892098500626e-16
phase-aligned residual ratio         = 0
threshold                            = 1e-12
```

The first comparable post-L `Q`, transition `16 → 17`, satisfies

```text
fidelity                         0.41218418597040296
projective chordal distance      0.587815814029597
phase-aligned residual ratio     0.3627055224780667
cross-layer residual fraction    0.6354837366786303
within-completed fraction        0.3484973795706644
within-active fraction           0.01601888375070525
residual IPR                     0.028813145414913203
effective support                34.70638091051374
```

The first post-L cross-interface residual matrix has singular energy fractions

```text
0.9412543259007439
0.05874567409925614
4.000021548207181e-33
```

This is a strong low-rank coherent interface response, not yet a propagation
law.

## Exact QGT candidate

For

```text
Ψ(c,φ) = normalize(O ⊕ exp(iφ)(0,c,1))
c = 55/144
```

SymPy obtains

```text
||O||²      = 4237600946909389 / 3302999463123360
g_cc        = 0.38699085670367994
g_φφ        = 0.24920374465801415
det(g)      = 0.09643957063897
Ω_cφ        = -0.16612883781755583
det(Ω)      = 0.027598790754611767
```

The metric is positive, the antisymmetric sector is nonzero, and all exact
checks pass. This result belongs to the declared layer-direct-sum observation
map. The experiment does not claim that this map is already the unique lawful
CF00 projector.

## Search verdict

**Geometry/QGT transition:** PASS.  
**Coherent cross-interface mode candidate:** PASS.  
**Emergent light:** NOT YET ESTABLISHED.  
**Particle identity:** NOT YET ESTABLISHED.

The remaining light gates are finite-speed relational transport, dispersion,
transversality, and long-range response. The remaining particle gates are
persistent relational identity, a causally driven worldline readout, and
interaction/scattering behavior.

## Validation status

Executed in the delivery environment:

- Python exact oracle: PASS
- Python recurrence/measurement tests: 7/7 PASS
- Python package-boundary tests: 3/3 PASS
- SymPy exact checks: PASS
- figure generation: PASS
- no-I/O notebook execution: 7/7 cells PASS

Not available in the delivery environment:

- Rust/Cargo target execution
- Lean/lake target execution

The package includes both target surfaces and run commands. Their absence is
reported as an environment limitation, not silently converted into validation.
