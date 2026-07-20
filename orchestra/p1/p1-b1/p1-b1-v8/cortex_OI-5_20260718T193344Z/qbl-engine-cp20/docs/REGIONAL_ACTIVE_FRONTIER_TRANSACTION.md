# Regional active-frontier transaction

## Purpose

A large retained world should process only the local cells participating in a
real causal interaction. CP10 turns that working set into an explicit bounded
frontier rather than advancing every cell under a global tick.

## Region state

A v0 region owns:

- a fixed-capacity array of Phase/world cells;
- one coordinator-scoped commit ID;
- no global simulation clock;
- no pending primitive queue;
- no persistent primitive word.

Each frontier item names:

- one region slot;
- the expected local commit ID;
- one admitted local cause batch;
- one local intent batch.

## Admission and validation

```text
1. validate participant count and slot range
2. reject duplicate participant slots
3. classify all-empty frontier as NO_WORK
4. reject partially empty frontiers
5. validate every expected local commit ID
6. reserve the next scoped coordination ID
```

All version checks complete before any local Phase/QBL transition is attempted.

## Canonical execution

Participants are processed in ascending zone-key order. Caller array order has
no semantic authority.

```text
clone bounded region state
for each canonical participant:
    local cell admits its own causes and intents
    local X_t autonomously selects B, Q, or L
    local Phase/Orthad and world state stage together
if any participant fails:
    discard the entire staged region
else:
    publish the staged region
    increment the scoped coordination ID
    emit one canonical frontier receipt
```

The regional coordinator never selects, queues, or interprets a primitive.

## Active-frontier invariant

Work scales with the participating causal frontier rather than the total world.
A cell outside the participant set is not evaluated and remains unchanged.

For disjoint participant sets `F1` and `F2`, the retained cell state must satisfy:

```text
commit(F1); commit(F2) == commit(F2); commit(F1)
```

provided both frontiers use valid versions and share no participants or mutation
targets.

## Current bound

The C11 reference supports at most eight cells per region. The Rust type fixes
its cell count at compile time. This bound is an executable checkpoint limit,
not a claim that a production region is limited to eight cells.
