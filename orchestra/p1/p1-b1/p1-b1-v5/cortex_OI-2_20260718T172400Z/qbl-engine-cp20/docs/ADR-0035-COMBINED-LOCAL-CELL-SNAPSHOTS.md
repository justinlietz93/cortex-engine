# ADR-0035: combined local-cell snapshots

## Decision

The persistence and streaming unit is one complete local Phase/world cell, not
one primitive-state fragment and not one entire region.

## Reasons

- local causality already establishes independent progression depths;
- region-wide save barriers would reintroduce unnecessary global coordination;
- Phase and world state must restore together to preserve CP8 atomicity;
- wide arithmetic must survive long-running cells;
- local version receipts are sufficient for stale-work rejection.

## Consequences

- snapshots are independently streamable;
- unrelated cells may continue during save/load of another cell;
- regional receipts are not serialized as local truth;
- lookup tables and capacity slack are rebuilt;
- a future region manifest may reference multiple cell snapshots without
  changing their individual format.
