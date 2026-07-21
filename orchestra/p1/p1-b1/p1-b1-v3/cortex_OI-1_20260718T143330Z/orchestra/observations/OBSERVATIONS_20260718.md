# Observations — 2026-07-18 Session

Stated as observations with reproduction steps. No interpretation is included.

## O1. Deep-run scale measurements against LIR predictions P1/P3

**Data:** `reference_outputs/L_CHECKPOINTS_gcc.csv` from orthad_implementation_handoff_20260717 (26 rows, one per L event over 10^9 ticks).

**Steps:** parse `L_tick` per row; compute successive inter-L gaps and their ratios; regress `closed_A` against log2(`L_tick`) by ordinary least squares; list `layer_points` and successive ratios.

**Results:**
- Inter-L gap ratios: 1.9333, 2.0172, 2.0085, 1.9915, 2.0021, 2.0011, 1.9989, 2.0003, then 2.0000 for all remaining seventeen consecutive ratios.
- Regression closed_A vs log2(L_tick): slope 0.9861, intercept −4.5658, R² 0.999509.
- layer_points sequence: 11, 20, 36, 71, 141, 278, 555, 1109, …, 72,498,719, 144,997,436, 289,994,870. Successive ratios approach 2.0000.
- LIR (Zenodo 19155667) prediction P3 states a stable inter-level ratio ρ; prediction P1 states N(L)/log(L/λ) converges to a nonzero bounded constant. The measured ratio locks at 2 and the measured depth-vs-log slope is 0.9861 with R² 0.9995.

**Reproduction:** Python csv + math over the CSV; no fitting parameters beyond the two OLS coefficients.

## O2. Textual coincidences between the QBL custody law and CF12

- CF12 (Zenodo 19163352) Definition 3.1 defines burden depth w(x) = log(u(x)v(x)) and aperture ε(x) = 1/(u(x)v(x)).
- QBL_PRIMITIVE_CUSTODY_AND_ORTHAD_LAW_v2.3 §6 defines B admission by comparison of the pair product uv (equivalently its logarithm) against capacity Δ(j) = 2^(2j) for j ≥ 3.
- The accepted Domain-0 axis (ACCEPTED_RESULTS.md) ends at i/4895; 4895 = 55·89, the floor-anchor pair product. 1/(55·89) equals the CF12 aperture expression evaluated at that pair.
- CF12/LIR trigger law: Bear(I,Aₙ) ∧ Sat(Aₙ) ∧ ¬Dis(I) ⇒ ∃Aₙ₊₁ ⊥ Aₙ ∧ Bear(I,Aₙ₊₁). Custody law §4/§6: L fires exactly when B is blocked and k = N_A−1; §2.3: pair, phase, and word carry through L unchanged; A ↦ A+1 opens a new axis (0,1).
- LIR Definition 1 truncation location: x*(δ) = λ ln(A/δ). Custody law §6 floor anchor: "the first carried pair produced by the final allowed refinement whose product lies beyond the final phase-position capacity."

**Steps:** side-by-side reading of the three documents; the pair-product factorizations checked by integer arithmetic (55·89 = 4895; 34·55 = 1870; 21·34 = 714; 13·21 = 273; 8·13 = 104; 5·8 = 40; 3·5 = 15; 2·3 = 6; 1·2 = 2).

## O3. Selector re-derivation from prose alone

**Steps:** implemented the selector in ~30 lines of Python using only custody law v2.3 §§1–6 text (Δ(j) capacities; nonterminal predicate u′v′ ≤ Δ(j); terminal predicate uv < Δ(j); Q admissible iff k < N_A−1; L otherwise). No reference code consulted.

**Results:** first 15 letters BQQBBBQBQBBQBBL; first 64 letters equal to DEEP_RUN_1B `first64` exactly; sha256 of the first 10,000 letters = `4c2b0500…132e`, equal to both hashes in SLOW_FAST_CROSSCHECK.json.

## O4. Deep-run reproduction from source

**Steps:** compiled `native/orthad_deep_runner.c` with gcc -O2 in this container; ran 10^9 ticks.

**Results:** all 21 fields of DEEP_RUN_1B_gcc.json matched, including word_hash_a/b, k = 7,112,339, j = 409,765,518, A = 26; L_CHECKPOINTS CSV byte-identical; wall time 4.85 s (206 M ticks/s here vs 286 M/s in the recorded run); `threshold_ambiguities` = 0.

## O5. f_B convergence

**Observation:** f_B = u/(u+v) over the B sequence converges to 1/φ² = 0.3819660… The pair follows Fibonacci steps; v/u → φ exponentially. Consequence recorded: placement position of successive B insertions converges exponentially while pair digit length grows linearly at log2(φ) ≈ 0.694 bits per B (0.410 bits per tick at the measured B fraction 0.5902).

## O6. Package verification results (this session)

- `p5-b3-v22_orthad-deep-execution_20260717T175655Z.zip` sha256 = `c3f5b81e…` matches SOURCE_INDEX.md. Closes the v22 provenance gap from the 2026-07-18 audit.
- orthad_work_mode_handoff_20260717: VERIFY.sh run fresh, exit 0; 67/67 manifest hashes OK; both nested package zips verify against sidecar sha256 files; the two authority documents byte-identical to the implementation-handoff copies.
- v1.3 rule migration produced and packaged (orthad_v1.3_migration_20260718.zip, sha256 `37b7d83b…`): rules v1.3 (`23106f22…`), YAML index, changelog with verbatim ratifying statements, trunk v6.4 (`825c7055…`), custody law v2.4 (`25c6e8e8…`). Rule ID count 14, order preserved.

## O7. Cortex archive observations

- XI_INTEGRATION_BLOCKER.md lists eight evidence items; artifact coverage for six exists in the v19–v22 packages; items 6 (Lean build execution) and 8 (world-intent mapping) have no artifact.
- LEAN_STATUS.json in v22: `compiled: false`, reason recorded as missing toolchain; `OrthadDeepExecution.lean` contains zero `sorry`.
- cp20_latency_ladder.csv: raw B 1.79 ns; custody step 31.6 ns; recovered-kernel Orthad step 87.2 ns; local commit 1.23 µs; cell snapshot encode 11.3 µs at 1552 B.
