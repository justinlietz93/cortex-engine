# Cortex XiPort Integration Plan — Full Orthad Engine

**Date:** 2026-07-18
**Scope:** replacing the inert `XiPort` (`NotDerived`) with the full lifted-object engine, at CP-grade engineering standards.
**Inputs:** cortex.zip (XI_INTEGRATION_BLOCKER.md, CP20 archive, latency ladder), orthad_implementation_handoff_20260717 (contract, oracles, v22).

## 1. Blocker evidence status

XI_INTEGRATION_BLOCKER.md lists eight required evidence items. Current artifact coverage:

| # | Required | Artifact | Status |
|---|---|---|---|
| 1 | Precise state type | IMPLEMENTATION_CONTRACT §1–2: Ξ̂ = (Ξ, completed tuple, active axis) | delivered |
| 2 | Deterministic transition/admission | Custody law §4 selector + §5–7 B/Q/L updates | delivered; independently re-derived from prose with exact 10^4-tick word agreement |
| 3 | Executable positive fixtures | five reference oracles, all reproduced byte-identically | delivered |
| 4 | Negative controls vs RST grammar | NEGATIVE_CONTROLS.json + VALIDATION_ORACLES required set | delivered |
| 5 | Portable reference implementation | Python oracles + orthad_deep_runner.c (compiles clean, reproduces 1B record) | delivered |
| 6 | Lean 4 companion | OrthadDeepExecution.lean shipped; LEAN_STATUS.json: not executed (no toolchain in container) | open: run `lake build` once on a machine with Lean 4 |
| 7 | Notebook reproducing fixtures without literal expected outputs | v19–v22 executed notebooks | delivered |
| 8 | Mapping Xi outputs → world intents, no hidden clock/scheduler | not in any package | open: design work (Section 3) |

## 2. Port surface

The port is read-only projection of retained state. Required query set from IMPLEMENTATION_CONTRACT §12, exposed as the `XiPort` trait:

```text
primitive_state() -> (A, u_view, v_view, theta, k, j)   // u_view/v_view: bit-length + top window
completed_layers() -> usize
active_layer() -> LayerRef
layer_points(a) -> usize
point(a, idx) -> ExactPoint            // reconstructed on demand
relation(a, i, b, j) -> bool           // same-layer strict order or cross-layer placement
chart_image(sign, a, idx) -> ExactPoint
transfer_image(dir, a, idx) -> ExactPoint
fingerprint() -> (word_hash_a, word_hash_b, xi_fp)
snapshot(tier) / restore(blob)
tick(n) -> TickReceipt                 // the only mutating call; internal selection only
```

Constraints carried from the accepted law:
- No call may pass a primitive choice in; `tick` takes only a count.
- No query result may be written back into retained state (read-only projection; ORTHAD-008).
- Chart/transfer/relation results are computed views, not stored tables (contract §2 representation boundary; cardinality-only state remains forbidden).

## 3. Item-8 design: cell state → world intents

Shape that satisfies the blocker's "no hidden clock or scheduler" requirement, using machinery Cortex already proved:

- World intents remain admitted causes. Nothing in the Orthad opens world work.
- A gameplay cause may read, through the port, any exact retained prefix quantity: layer count, layer sizes, boundary carry letters, fingerprints, specific points/relations.
- The ratified decision needed from the owner: the whitelist of port queries that causes may consume, recorded as a short addendum to WORLD_EXECUTION_CONTRACT_V0. Candidate whitelist: `completed_layers`, `layer_points`, `fingerprint`, `relation` — deferring `point`-level reads until a use case demands them.
- Negative control: a cause consuming a non-whitelisted query fails admission; a replay with the whitelist enforced reproduces the world byte-identically.

## 4. Placement in the latency ladder

Current measured ladder (ns): raw B 1.79 → custody step 31.6 → recovered-kernel Orthad step 87.2 → local commit 1,226 → pair commit 4,784 → cell snapshot 11,328.

Full-engine step budget: selector work is bit-length comparison + integer index updates (Section 4 of the persistence doc); L adds a tuple append. Target ≤ 300 ns/step mean, i.e., between the recovered kernel and 25% of a local commit, keeping transactions the dominant cost. Benchmark gate: extend `benchmark` make target with `orthad_full_step` and fail CI if mean exceeds budget on the Acer target.

Query costs are depth-dependent (point reconstruction), not tick-path costs; they bill to the consumer, mirroring how effect consumption bills outside the commit path today.

## 5. Implementation sequence (one release at a time)

1. **CP-O1 — core crate.** `orthad-core` (Rust): retained state, selector with bit-window fast path + exact escalation, B/Q/L updates, fingerprints. Acceptance: reproduce all five Python oracles at the seven checkpoints; reproduce first64 and the 10^4-tick word sha256 (`4c2b0500…`); zero escalations counted over 10^8 ticks; escalation path unit-tested by forced corruption.
2. **CP-O2 — views.** Charts, transfers, relation queries as lazy exact views. Acceptance: chart consistency residual 0, transfer inverse residual 0, transfer naturality residual 0 against the v21 grid model at 2 L-events.
3. **CP-O3 — persistence.** Tier 0/1/2 per the persistence doc; CP12 snapshot block extension. Acceptance: snapshot round-trip residual 0; replay continuation residual 0; T0 regeneration matches T1 load state exactly at 10^7 ticks.
4. **CP-O4 — XiPort swap.** Replace `NotDerived`; wire the item-8 whitelist; port the negative controls into the Rust test suite. Acceptance: full VALIDATION_ORACLES long-run list, all residuals 0; existing CP0–CP20 regression suite unchanged.
5. **CP-O5 — deep validation.** 10^9-tick run on the Acer target; compare all 21 fields + L checkpoints against DEEP_RUN_1B; benchmark ladder updated.

Each step ships with its own manifest, claim register, and deterministic zip, matching the v19–v22 package standard.

## 6. Risk register

- Bit-window escalation frequency at depths ≫ 10^9 is unmeasured; mitigated by the exact path and the counter (fail loudly, never silently).
- Big-integer arithmetic in Rust without crates.io: implement minimal unsigned bignum in-repo (add, compare, multiply, bit-length); the selector needs nothing else. Exact point reconstruction needs rational normalization; scope it to CP-O2.
- Snapshot format versioning: new Orthad block must leave existing CP12 decoding untouched; version byte + length prefix.
- Lean gate (blocker item 6) is environmental, not mathematical; schedule `lake build` before CP-O4 sign-off.
