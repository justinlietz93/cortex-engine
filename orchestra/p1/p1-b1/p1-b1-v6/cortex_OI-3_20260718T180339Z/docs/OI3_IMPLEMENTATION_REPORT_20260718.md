# OI-3 implementation report

**Date:** 2026-07-18  
**Checkpoint:** OI-3  
**Decision:** ADR-0018  
**Implementation status:** complete; M3 Rust 1.77 target confirmation pending

## Outcome

OI-3 adds exact full-lifted-state persistence and independent residency to
`orthad-core` without changing the accepted recurrence, tick signature,
canonical fingerprint, query contract, CP12 implementation, or CP17 behavior.

The public persistence surface is:

```text
CellBinding
SnapshotReceipt
encode_snapshot / decode_snapshot
extend_cp12_snapshot / split_cp12_snapshot
LiftedResidency
```

`OrthadSnapshotV1` stores the source cell binding, lifted commit version,
complete `OrthadCanonicalV1` bytes, canonical fingerprint, Orthad v1.3 rule
lock, and a container SHA-256. The canonical bytes retain the exact word,
complete ordered hierarchy, relation constructor, both chart descriptors, and
both typed transfer descriptors.

Decode builds a private candidate, checks exact re-encoding, then replays the
retained word from the accepted initial state before publication. A corruption
with recomputed canonical fingerprint and container checksum is therefore
rejected when it disagrees with the self-emitted recurrence.

## CP12 and residency boundary

The frozen CP12 bytes remain an unchanged prefix. OI-3 appends one
length-delimited Orthad extension and splits the prefix at the exact
`total_size` recorded by CP12. Only the byte-identical prefix is passed to the
existing CP12 decoder. A bare CP12 snapshot is classified as legacy-only and
is never silently promoted into a full lifted state.

`LiftedResidency` contains either one validated resident state or one exact
snapshot. Eviction performs encode and full decode verification before dropping
the resident state. Restore validates a complete candidate before publication.
Neither operation executes a tick. Independent residency containers advance
independently and an evicted container cannot advance.

Fable's seed tiers, geometric checkpoints, zero-byte views, and automatic tier
policy remain deferred.

## Verification implemented

Twelve OI-3 Rust controls cover:

- golden snapshot bytes and SHA-256 at ticks 0, 15, 45, and 103;
- exact round-trip, query preservation, and destroy/load/continue equivalence;
- invalid magic, version, rule lock, binding, checksum, length, nonminimal
  number, fingerprint, component descriptor, word padding, and trailing data;
- semantic word corruption after recomputing both hashes;
- byte-identical CP12 prefixes and explicit legacy-only classification;
- atomic failed restore and successful retry;
- restore from a cold snapshot;
- independent residency with no shared cadence.

The independent offline model at
`offline-dev-validation/oi3_persistence_reference.py` passes 10 of 10 controls.
Its locked outputs are:

| Tick | Snapshot bytes | Snapshot SHA-256 |
|---:|---:|---|
| 0 | 266 | `d9330212f7f99668e19cd66a02621d7f0239b794ed895118fa3b086a5a5e237c` |
| 15 | 355 | `9b8c0580451f1c1b493800e086c7fa7ba907ad0acd448de685753c5e9c70b7ca` |
| 45 | 562 | `fd2dff3931d8af43c11cd187f6971e4fb4ef1ae377c102e26617cf2211060cb5` |
| 103 | 1184 | `4fca7559caac273f65a99435b6fcd2f247de9d455bfa2c031621d295ffe5be12` |

The offline model remains outside `orthad-engine/` and is not a Cargo input,
engine dependency, linked component, runtime surface, or recurrence authority.

## Validation status

An isolated Rust 1.85 toolchain compiled the updated workspace. All 4
`orthad-arithmetic` tests, all 35 `orthad-core` tests, and both compile-fail
doctests passed with zero failures and zero warnings.

The accepted OI-2 Rust 1.77 run, complete CP0 through CP20 regression, and both
prior offline suites are recorded at
`../offline-dev-validation/OI2_RUST_1_77_TARGET_RESULTS_20260718.md`.

M3 becomes complete when the updated OI-3 workspace passes on Rust 1.77:

```bash
cd orthad-engine
cargo test --workspace --all-targets
cargo test --workspace --doc
```

The target run should contain 4 `orthad-arithmetic` tests, 35 `orthad-core`
tests, and 2 compile-fail doctests, with no warnings.
