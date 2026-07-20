# ADR-0039: Evictable origin and deterministic return journey

## Decision

After a completed cross-zone handoff, an empty origin cell may be encoded with
the CP12 combined snapshot and removed from resident memory. The active cell
continues independently. Restoration must reproduce the exact retained origin
state before any return transaction is admitted.

A return is a new explicit two-cell cause. It is not triggered by snapshot
availability, asset completion, wall-clock time, or a global scheduler. Each
participant autonomously selects one QBL primitive and both Phase/world changes
publish together.

## Consequences

- open-world memory use can scale with resident cells rather than all retained
  cells;
- inactive zones remain exact and wordless on storage;
- active zones do not wait for unrelated evicted zones;
- corrupt or mismatched snapshots cannot enter the simulation;
- backtracking preserves stable traveler identity and health;
- there is still no global tick or external primitive dispatcher.

## Rejected alternatives

- retaining every zone in memory indefinitely;
- treating snapshot load completion as direct simulation authority;
- advancing an evicted zone through a global cadence;
- dispatching `B`, `Q`, or `L` from a residency manager;
- persisting the primitive word to reconstruct the origin.
