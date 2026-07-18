# CP6: Canonical wordless snapshot and restoration

## Objective

Persist the authoritative fixed-width custody-plus-local-Orthad state without retaining or replaying the primitive word.

## Implemented

- canonical 96-byte little-endian header;
- canonical 40-byte retained-axis records;
- CRC-64/ECMA-182 integrity check;
- native C11 measure, encode, and atomic decode functions;
- Rust-owned `OwnedOrthadState` and independent codec;
- Rust temporary-file, file-sync, rename, and directory-sync save path;
- separate-process CLI save, inspect, and resume commands;
- deterministic transition-45 golden fixture;
- exact resume from transition 45 through transition 64;
- corruption, truncation, version, reserved-field, semantic, overlap, and axis-capacity controls.

## Acceptance results

```text
CP0–CP5 native regressions:               PASS
native deterministic prefixes 0..80:      81/81 PASS
transition-45 destroy/restore/continue:    PASS
single-byte corruptions rejected:          216/216
truncations rejected:                      216/216
semantic corruption with valid checksum:   PASS
GCC ASan/UBSan/LSan:                       PASS
GCC static analyzer:                       PASS
Clang optimized regression:                PASS
Clang UBSan CP6:                            PASS
snapshot schema audit:                     PASS
```

Rust source is complete but Cargo was unavailable in the packaging environment. The target-machine command is `cargo test --workspace`.

## Golden continuation

Snapshot prefix:

```text
transition=45
A=2
k=0
quarter_turns=16
q=(317811,514229)
axis_count=3
snapshot_bytes=216
stored_word_bytes=0
```

After restoration plus 19 transitions:

```text
A=2
k=8
quarter_turns=24
q=(63245986,102334155)
axis_count=3
```

This equals uninterrupted execution through transition 64.

## Boundary

CP6 does not provide wide-limb pair arithmetic or the complete dual-chart Orthad. The later full lifted object, primary-pairing, lens-matrix, and directed-transfer recurrence are complete and ready for exact post-CP20 integration. CP6 remains a historical pre-integration checkpoint.
