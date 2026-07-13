# QBL Engine CP0–CP9

This repository contains the accepted CP0–CP8 stack and CP9's first
hierarchical cross-cell causal transaction.

## Current architecture

```text
local admitted work
    -> autonomous local B > Q > L selection
    -> local Phase/Orthad and world commit

cross-cell dependency
    -> verify exact local versions
    -> stage each complete local transaction
    -> publish every participant or none
    -> emit one scoped causal receipt
```

There is no global simulation tick and no coordinator-owned primitive queue.
Each local custody state still selects its own `B`, `Q`, or `L`.

## Closed checkpoints

- **CP0:** native ABI and assembly linkage.
- **CP1:** exact balanced refinement `B(u,v)=(v,u+v)`.
- **CP2:** non-mutating autonomous primitive admission.
- **CP3:** atomic assembly-owned custody transition.
- **CP4:** optional packed-word oracle for finite-prefix verification.
- **CP5:** transient primitive mutation of the recovered local Orthad.
- **CP6:** canonical wordless snapshot and restoration.
- **CP6.1:** semantic equality ignores unused axis-buffer slack.
- **CP7:** one-zone admitted-cause world core.
- **CP8:** local-causal Phase/world cell with joint commit and rollback.
- **CP9:** version-guarded atomic coordination of two local cells.

## CP9 regional coordinator

`phase-causal` is a zero-dependency `#![no_std]` Phase Calculus-specific crate.
It is not a generic task scheduler.

A CP9 coordinator:

- orders participants canonically by zone key;
- checks each expected local commit ID;
- clones each complete Phase/world cell into staging storage;
- asks each staged cell to perform its own local transaction;
- commits both complete states only after both succeed;
- increments one coordinator-scoped commit ID;
- records both autonomously selected primitives in a disposable receipt.

A coordinator does not invoke the QBL assembly step directly. It does not pass a
primitive into a cell. One participant can select `B` while another selects `Q`
because their retained states differ.

## Hierarchical causality

The engine direction is:

```text
globally retained
locally advanced
hierarchically coordinated
```

The transaction pattern may repeat at interaction, region, zone, and world
boundaries, but higher levels participate only when dependencies cross lower
ownership boundaries.

The full design discussion is in:

- `docs/FRACTAL_QBL_CAUSAL_ARCHITECTURE.md`
- `docs/HIERARCHICAL_CAUSAL_PAIR_TRANSACTION.md`
- `docs/ADR-0032-HIERARCHICAL-CAUSAL-GRAPH.md`

## Build and test

Native requirements: x86-64 Linux, a C11 compiler, GNU-compatible assembler,
`make`, `nm`, `objdump`, and `ar`.

```bash
make clean
make check
make sanitizer
make analyze
make benchmark
```

Rust 1.77 or later:

```bash
cargo test --workspace
cargo run -p phase-causal-cli -- pair-demo
cargo run -p phase-causal-cli -- rollback
cargo run -p phase-causal-cli -- stale
```

There are no crates.io dependencies.

## Expected CP9 demo

```text
coordination_commit_id=1
first_primitive=B
second_primitive=Q
first_local_commit_id=1
second_local_commit_id=2
left_actor_health=91
right_actor_health=73
global_tick_present=false
external_primitive_dispatch=false
```

## Mathematical boundary

The implemented Orthad component remains the recovered local active-axis kernel:

```text
B: a -> a*u/(u+v)
Q: a -> i*a
L: latch the completed direction and open the next active direction
```

The complete all-depth primary pairing, opposed lens matrices, and directed
transfer recurrences remain **NOT YET DERIVED**. CP9 introduces coordination
semantics only and adds no mathematical placeholders.
