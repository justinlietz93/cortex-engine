# CP8: Local-Causal Phase World Transaction

## Status

Native implementation and packaging-host validation complete. Rust target validation pending on the Acer.

## Purpose

CP8 proves that one admitted local work item can advance the specialized Phase Calculus state and the local world state under one function-level commit boundary without importing a global tick or assigning gameplay meaning to `B`, `Q`, or `L`.

## Local transaction

```text
no admitted work
    -> no Phase mutation
    -> no world mutation

admitted local work
    -> stage one autonomous QBL/Orthad transition
    -> execute the canonical CP7 world transaction
    -> on world fault, discard staged Phase state
    -> on Phase fault, do not call world commit
    -> on success, publish both states
```

The cause admits a local transaction. It does not choose the primitive. The assembly kernel remains the sole selector of `B`, `Q`, or `L`.

## Implemented

- zero-dependency `#![no_std]` Rust `phase-world` crate;
- independent C11 reference implementation;
- fixed inline axis storage with no hot-path allocation;
- one bounded `PhaseWorldCell` per local causality domain;
- joint success receipt containing a transient primitive;
- no-work stability;
- world-fault rollback of staged Phase state;
- Phase-fault prevention of world commit;
- independent local progression depths across cells;
- static audit against global cadence, persistent word storage, and primitive-to-gameplay branching.

## Atomicity scope

CP8 establishes function-level atomicity under exclusive cell access. A caller observes either the complete pre-transaction state or the complete returned post-transaction state.

Crash-consistent persistence of the combined Phase plus world cell is not yet implemented. That is a later persistence checkpoint.

## Local progression

Each accepted local transaction advances exactly one smallest Phase transition in this checkpoint. This is not a clock rate, frame rate, or universal cadence. A cell that receives no work does not advance.

The one-step coupling is the smallest executable atomicity proof. It does not yet claim that every future derived physical event will always close in exactly one primitive.

## Exit gate

CP8 closes when:

- 1,000 no-work calls leave the cell byte-identical;
- one valid cause commits both Phase and world exactly once;
- a world fault leaves Phase and world unchanged;
- an Orthad capacity fault leaves Phase and world unchanged;
- two cells can accumulate different local commit depths without cross-mutation;
- identical world intents retain identical meaning under different transient primitives;
- production code contains no global cadence, word log, or primitive-to-gameplay branch;
- all CP0–CP7 regressions remain green.
