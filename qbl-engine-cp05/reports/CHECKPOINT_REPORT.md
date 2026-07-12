# CP5 Checkpoint Report

## Status

**PASS: transient primitive -> retained local Orthad mutation**

CP5 directly tests the corrected production-state rule:

```text
select one B/Q/L
mutate custody and retained local Orthad state
return the letter only as an observational receipt
discard the letter
continue from retained state alone
```

No word pointer, word capacity, word length, previous symbol, or history digest is present in `qbl_orthad_local_state_u64`.

## Implemented exact component

The recovered active-axis descendant is stored as

```text
a = i^phase_quadrant * origin_product/current_product
```

For the current fixed-width pair profile, both products are exact unsigned 128-bit values stored as two limbs.

- `B` replaces `current_product` with the new carried pair product.
- `Q` advances `phase_quadrant` modulo four.
- `L` latches the completed axis and appends a new identity axis with `origin_product == current_product`.

This representation exactly realizes the recovered local kernel without multiplying or rescanning a prior word.

## Canonical first-domain result

Observed verification prefix:

```text
BQQBBBQBQBBQBBL
```

Retained state after the first `L`:

```text
A=1, k=0, quarter_turns=5, q=(55,89)
axis_count=2

axis 0:
    latched
    phase quadrant 1
    origin product 1
    current product 4895
    exact value i/4895

axis 1:
    active
    phase quadrant 0
    origin product 4895
    current product 4895
    exact value 1
```

The printed prefix is not retained by or supplied to the CP5 kernel.

## 64-transition result

```text
L positions: 15, 45
transition 64: B
A=2, k=8, quarter_turns=24
q=(63245986,102334155)
axis_count=3
```

Retained local axes:

```text
axis 0: phase 1,  origin 1,            current 4895,             latched
axis 1: phase 3,  origin 4895,         current 163427632719,     latched
axis 2: phase 0,  origin 163427632719, current 6472224534451830, active
```

## Decisive tests

- CP4 trace oracle and CP5 wordless execution selected the same primitive for all 64 tested transitions.
- Destroying each receipt before the next call did not affect continuation.
- Corrupting and erasing the separate packed trace did not affect custody or axes.
- A snapshot at transition 45 containing only custody and retained axes continued identically to transition 64.
- `ORTHAD_FULL` and `INVALID_ORTHAD` failures preserved state, axes, axis count, and receipt byte-for-byte.
- Assembly and independent C reference agreed over **55,800** generated coherent local-Orthad states.
- All CP0–CP4 regression tests remained green.

## Native validation

```text
GCC 14.2 check:                         PASS
GCC AddressSanitizer + UBSan:           PASS
GCC LeakSanitizer:                      PASS
Clang 17 check:                         PASS
Clang AddressSanitizer + UBSan:         PASS
Assembly object audit:                  PASS
Executed notebook claims:               5/5 PASS
```

Clang sanitizer execution used `detect_leaks=0` because LeakSanitizer is unstable in the packaging container. GCC completed the same suite with leak detection enabled. The Makefile defaults to `detect_leaks=1` and permits an explicit override.

The assembly objects contain no undefined symbols or system-entry instructions. The step object uses seven internal calls for accepted kernel reuse and local range checks; no external runtime call exists.

## Differential totals retained from all checkpoints

```text
CP1 bounded ordered pairs:              524,800
CP2 exhaustive inspection states:       786,240
CP2 generated inspection states:        250,000
CP3 exhaustive transition states:       386,880
CP3 generated transition states:        250,000
CP4 generated packed-word states:       300,000
CP5 local-Orthad states:                 55,800
```

## Packaging-host benchmark

The packaging host is not the Acer target and its timings must not replace target measurements.

```text
raw B refinement:                        1.634 ns
admission inspection:                   12.479 ns
bare atomic primitive:                  42.75–44.00 ns
primitive plus packed CP4 trace:        50.61–51.01 ns
primitive plus retained local Orthad:
    B:                                  93.744 ns
    Q:                                  93.225 ns
    L:                                 113.648 ns
```

The CP5 path currently prioritizes validation and atomicity. It validates state/axis coherence and reuses the accepted CP3 transition. Optimization is deferred until the full intended retained structure is clearer.

## Rust status

The Rust ABI, wrapper, reference implementation, CLI command, and unit test were updated for CP5. Cargo and `rustc` were unavailable in the packaging environment, so that surface remains source-complete but uncompiled here. It should be independently run on the Acer target.

## Exact boundary

CP5 does **not** prove that the recovered local axis alone permanently distinguishes every possible history. It tests the transient-letter rule on the exact component currently available.

Still not recovered or derived in the clean chain:

- the primary relation `P_t`;
- the two counter-oriented chart matrices;
- the two directed transfer blocks;
- their complete `B/Q/L` recurrences;
- the theorem that the completed Orthad is state-complete for every future and projection.

No placeholder matrices or guessed transfer law were introduced.
