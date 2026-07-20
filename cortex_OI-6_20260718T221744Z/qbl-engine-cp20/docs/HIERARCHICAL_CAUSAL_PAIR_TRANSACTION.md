# Hierarchical causal pair transaction

## State

A CP9 pair transaction contains:

- one scoped regional coordinator;
- two distinct Phase/world cells;
- one expected local commit ID per participant;
- one local cause/intent batch per participant;
- one canonical cross-cell receipt.

## Admission

Both participants must contain work. If both are empty, the result is `NO_WORK`.
If exactly one is empty, the pair request is rejected because a cross-cell
transaction may not silently advance an unrelated participant.

## Validation order

Participants are ordered by zone key. This canonical order controls:

- stale-version checking;
- participant fault precedence;
- receipt ordering.

Caller argument order has no semantic effect.

## Atomic algorithm

```text
1. validate distinct cells and distinct zone keys
2. classify no-work or missing-participant work
3. order participants by zone key
4. verify both expected local commit IDs
5. clone both complete Phase/world cells
6. run participant 1 against its staged clone
7. run participant 2 against its staged clone
8. if either fails, discard both clones
9. publish both complete clones
10. increment the scoped coordination commit ID
11. emit one canonical receipt
```

Each participant's `PhaseWorldCell::transact` remains responsible for autonomous
QBL selection and local Phase/world atomicity.

## Invariants

- No coordinator field stores a primitive queue.
- The coordinator never invokes the assembly QBL step directly.
- One participant may select `B` while another selects `Q` or `L`.
- Stale input fails before any participant mutation.
- A fault in the second participant does not publish the first staged result.
- Unrelated cells remain byte-identical.
- Coordination IDs are scoped and do not define a global cadence.
- The primitive is retained only in the disposable receipt.

## Current limit

The v0 transaction has exactly two read-write participants with the same static
capacity profile. General N-way coordination and read-only participants are
future checkpoint work.
