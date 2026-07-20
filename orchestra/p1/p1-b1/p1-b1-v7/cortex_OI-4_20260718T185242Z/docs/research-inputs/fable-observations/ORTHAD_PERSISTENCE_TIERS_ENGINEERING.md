# Orthad Engine Persistence Tiers — Engineering Design

**Date:** 2026-07-18
**Scope:** storage and working-representation design for the standalone lifted-object engine and its Cortex integration.
**Inputs:** orthad_implementation_handoff_20260717 (contract, oracles, v22 deep-run outputs), cortex.zip (CP20 latency ladder, CP12 snapshot format, CP17 residency machinery).

## 1. Measured constants this design is built on

| Quantity | Value | Source |
|---|---|---|
| Selector throughput (C, gcc -O2) | 206–286 M ticks/s | DEEP_RUN_1B_gcc.json perf; reproduced locally at 206 M/s |
| 1B-tick regeneration wall time | 3.5–4.9 s | same |
| Pair growth rate | log2(φ) ≈ 0.694 bits per B; B fraction 0.5902; net ≈ 0.410 bits/tick | 1B counts: B=590,234,483 of 10^9 |
| Pair size at 10^9 ticks | ≈ 51 MB per integer (u, v each) | 0.410 × 10^9 bits |
| Completed layers at 10^9 ticks | 26 | DEEP_RUN_1B |
| Layer count vs ticks | A(t) ≈ log2(t) − 4.57, R² 0.9995 | L_CHECKPOINTS regression |
| Inter-L tick gap ratio | → 2.0000 (locked from layer ~8) | L_CHECKPOINTS |
| Threshold test digit demand | threshold_ambiguities = 0 over 10^9 ticks | DEEP_RUN_1B |
| f_B = u/(u+v) limit | → 1/φ² = 0.3819660... exponentially | Fibonacci ratio convergence |
| Cortex cell snapshot encode/decode (1552 B) | 11.3 µs / 11.4 µs | cp20_latency_ladder.csv |
| Cortex local Phase/world commit | 1.23 µs | same |
| Recovered-kernel Orthad step | 87.2 ns | same |

## 2. Tier definitions

### Tier 0 — seed persistence (archive / cold cells)
Stored: initial state identifier, tick count t, word_hash_a, word_hash_b, optional layer-boundary tick list (A × u64; 26 entries at 10^9).
Size: O(log t). Tens of bytes plus the boundary list.
Restore: regenerate by running the selector from seed to t. Cost is linear in t: ~3.5 s per 10^9 ticks in C; ~5 ms per 10^6 ticks.
Verification on restore: recompute both word hashes and compare; compare layer-boundary ticks if stored.

### Tier 1 — checkpoint persistence (warm cells / fast restart)
Stored: Tier 0 fields plus exact Ξ coordinates (A, u, v, θ, k, j) and per-layer floor-anchor pairs if random layer access is required.
Size: dominated by the current pair, ≈ 0.41·t bits per integer. Kilobytes at 10^6–10^7 ticks; 51 MB per integer at 10^9.
Optional geometric checkpointing: store Ξ at every L boundary. Because inter-L gaps double, total checkpoint mass ≈ 2× the final pair size. Buys O(gap) instead of O(t) recompute for access to any layer's construction interval.
Restore: direct load; continue ticking immediately.

### Tier 2 — materialized views (hot cells / query cache)
Stored in memory only: explicit point tuples, chart maps, transfer maps for layers currently under query.
Never persisted. Evictable at any time. Rebuilt from Tier 1/Tier 0 on demand.
This mirrors CP17 residency: memory custody, not simulation authority.

## 3. What is never stored

- P_t, both charts, both transfers: generated views. Plus chart = factorwise identity; minus chart = factorwise reversal; transfers = chart composition; mixed blocks = full Cartesian placement. Zero bytes.
- The primitive word W beyond its rolling hashes: retained semantically (deterministic function of seed + depth), witnessed by word_hash_a/b. Material word storage stays behind test/debug features, matching the CP4 → CP12 word-custody decision already accepted in Cortex.
- Layer point tuples: each completed layer is reconstructible from its domain's construction interval (replay) or from stored floor-anchor pairs (Tier 1 option).

## 4. Working representation of the pair (hot path)

The selector needs only the comparison u'v' vs Δ(j) (nonterminal) or uv vs Δ(j) (terminal), with Δ(j) = 2^(2j) for j ≥ 3.

Design:
- Maintain bit-length of u·v incrementally (bit length of a Fibonacci-step product is computable from the previous length plus a bounded correction; keep a top window of W digits, e.g., 128 bits, to resolve the correction).
- The comparison is then bit-length vs 2j, exact except when bit lengths tie; resolve ties from the top window; escalate to exact arithmetic only if the window is insufficient.
- Instrument the escalation counter exactly as the C runner instruments threshold_ambiguities. Measured demand over 10^9 ticks: zero escalations. Keep the exact-arithmetic path present and tested regardless.
- Requirement (ORTHAD-013 / ORTHAD-008 compliance): the windowed representation is a working accelerator for an exact quantity, never a replacement. Any code path that would feed a truncated value back into retained state must instead trigger recompute-from-seed or Tier 1 load of the exact integers. Negative control required: corrupt the window, assert the escalation path catches it against the fingerprint.

Consequence: resident working set per cell is O(log t) — Ξ scalar fields, bit-length, top window, hashes — with the exact pair demoted to Tier 1/Tier 0.

## 5. Per-cell tier policy (Cortex integration)

- Policy knob per world cell: {T0, T1, T1+geometric, pin-T2-layers=[...]}.
- Default: active zone cells at T1; nonresident route/graph members at T0; layers touched by current queries at T2.
- Eviction motion identical to CP17: encode → verify fingerprint → drop residency. Restore motion: load/regenerate → verify word hashes and layer boundaries → admit.
- Snapshot format: extend the CP12 combined local-cell snapshot with a versioned Orthad block containing the Tier 0/Tier 1 fields. At game-relevant depths (10^6–10^7 ticks) the block is single-digit KB, keeping encode/decode in the existing tens-of-µs class.

## 6. Restore-cost table (per cell)

| Depth t | T0 size | T0 restore | T1 size | T1 restore |
|---|---|---|---|---|
| 10^6 | ~250 B | ~5 ms | ~110 KB | load |
| 10^7 | ~250 B | ~50 ms | ~1.1 MB | load |
| 10^9 | ~300 B | ~3.5–5 s | ~103 MB | load |
| 10^12 | ~350 B | ~1 h | ~100 GB | load |

(T1 sizes are 2 × 0.41·t bits plus small fields; T0 restore assumes the measured 2×10^8 ticks/s.)

## 7. Verification contract

Every tier transition verifies: word_hash_a, word_hash_b, layer count, layer-boundary ticks (if stored), and — for T1 — a fingerprint over Ξ. Long-run acceptance residuals from VALIDATION_ORACLES apply unchanged: snapshot round-trip residual 0, replay continuation residual 0, old-layer mutation residual 0.
