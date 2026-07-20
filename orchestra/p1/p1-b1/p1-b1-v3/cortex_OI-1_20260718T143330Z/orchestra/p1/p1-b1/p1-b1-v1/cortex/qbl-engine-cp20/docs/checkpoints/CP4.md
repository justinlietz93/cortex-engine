# CP4: Exact Packed Primitive-Word Custody

## Purpose

Make the exact ordered primitive word part of the working retained state. A successful primitive mutation and its two-bit word append must succeed together. Any capacity, state, or encoding failure must preserve all caller-owned state.

## Included behavior

- 64-byte retained-state ABI;
- caller-provided packed word buffer;
- `00/01/10/11` unused/B/Q/L encoding;
- assembly-owned `qbl_step_record_u64`;
- exact word-length advancement;
- dirty-slot rejection;
- full-buffer rejection;
- independent C and Rust references;
- exact first-domain and 64-prefix golden fixtures;
- replay and tamper-detection tests;
- benchmark of recorded B, Q, and L transitions.

## Excluded behavior

- buffer growth or allocation in assembly;
- wide-limb arithmetic;
- disk persistence;
- arbitrary-origin history proof;
- Orthad matrices, pairing, or transfers;
- projection;
- any fixed transition cadence.

## Public interface

```c
uint32_t qbl_step_record_u64(
    qbl_retained_state_u64 *state,
    qbl_transition_u64 *transition
);

uint32_t qbl_word_get_u2(
    const uint8_t *bytes,
    uint64_t length,
    uint64_t index,
    uint32_t *primitive
);
```

## Acceptance results

```text
All CP0–CP3 tests retained:                 PASS
CP4 generated differential cases:         300,000
Canonical first-domain packed bytes:      PASS
Four-slot byte-boundary transition:       PASS
Full-buffer failure atomicity:             PASS
Dirty-slot failure atomicity:              PASS
Underlying-step failure atomicity:        PASS
Exact 64-prefix decode and replay:         PASS
Tampered-word negative control:            PASS
Transition 64 remains B:                  PASS
GCC / Clang:                              PASS
ASan / UBSan:                             PASS
GCC static analyzer:                      PASS
Assembly object audit:                    PASS
```

## Golden result

```text
BQQBBBQBQBBQBBL
69659635
```

## Benchmark baseline

Packaging-host isolated recorded-transition measurements:

```text
B: 53.298 ns
Q: 50.926 ns
L: 51.903 ns
```

These include full CP3 validation and selection, stack-local transaction construction, word-slot validation, two-bit append, state commit, length commit, and receipt commit. They are not target-Acer or whole-engine results.

## Known limitations

The fixed-width profile reaches `NEEDS_WIDE_PAIR` when `u+v` cannot be represented in `u64`. Word storage is fixed at initialization. The function-level transaction is not yet a crash-consistent persistent transaction.

The CP4 wrapper reuses the CP3 transition through one internal assembly call. No external symbol, runtime, allocation, or syscall is introduced. If measurement later shows this call materially matters, it may be inlined only while retaining differential equivalence.

## Next refinement

CP5 introduces capacity-safe long execution:

- fixed-capacity multi-limb pair storage;
- explicit required-capacity result;
- caller-owned word-page provisioning;
- deterministic retry with no duplicate primitive append;
- exact equivalence to the arbitrary-precision reference.
