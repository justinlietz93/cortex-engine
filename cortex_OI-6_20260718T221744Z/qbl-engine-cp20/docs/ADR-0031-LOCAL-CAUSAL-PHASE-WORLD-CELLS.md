# ADR-0031: Local-Causal Phase World Cells

## Status

Accepted for CP8.

## Decision

Use Phase Calculus-specific local cells rather than one global simulation tick or a generic physics plug-in kernel.

Each cell combines one retained local Phase/Orthad state with one bounded world-state domain. Admitted local work stages one autonomous primitive mutation and one canonical world transition. Both publish together or neither publishes.

## Rationale

- preserves QBL primitive autonomy;
- avoids genre-specific primitive meanings;
- permits independent local progression depths;
- avoids mandatory world-wide recomputation;
- keeps Phase data in fixed inline storage;
- retains deterministic world mutation and rollback;
- allows later research discoveries to enlarge the Phase state directly.

## Rejected alternatives

### One global world tick

Rejected because inactive world state would be repeatedly revisited and all local domains would be forced through one cadence.

### One Orthad for the entire materialized world

Rejected as the default execution unit because unrelated local work would contend on one retained mutation boundary.

### Generic interchangeable physics kernel

Rejected because this engine is intentionally specialized for Phase Calculus semantics and low-level layouts.

### Primitive-to-gameplay dispatch

Rejected because it invents meanings not supplied by Phase Calculus and narrows the engine to one game design.

## Consequences

- local cells require explicit boundary messaging;
- coupled persistence remains to be added;
- cell partitioning policy remains an engine design problem;
- the completed full dual-chart Orthad is ready to replace the local kernel through a canonical versioned engine revision, not a plug-in mechanism.
