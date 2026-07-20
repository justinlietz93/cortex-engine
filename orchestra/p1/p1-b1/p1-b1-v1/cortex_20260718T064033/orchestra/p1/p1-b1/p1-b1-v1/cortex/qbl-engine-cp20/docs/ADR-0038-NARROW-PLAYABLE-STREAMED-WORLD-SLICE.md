# ADR-0038: Narrow playable streamed-world slice

## Status

Accepted for CP15.

## Decision

Compose the CP11 wide local Phase/world cell, CP13 version-tagged effect
pipeline, and CP14 completion stream into one fixed-capacity streamed-zone
workflow.

A completion may satisfy a resource precondition, but it may not directly
mutate world state. Zone activation requires an explicit admitted gameplay cause
and exact equality between the completion source version and current local
source version.

The activation transaction stages one autonomous local QBL/Orthad step and one
world mutation, then publishes both or neither.

## Rejected alternatives

### Completion directly activates the world

Rejected because impure I/O timing would gain simulation authority.

### Coordinator selects a primitive after completion

Rejected because primitive selection belongs exclusively to local QBL custody.

### Global frame or streaming tick

Rejected because inactive cells must not advance and unrelated regions must not
share a causal cadence.

### Accept any completed asset regardless of source version

Rejected for direct activation because a late completion could mutate a world
state different from the state that requested it.

## Consequences

- completion admission is observational;
- explicit local causes remain the only world-admission path;
- stale completion is rejected before local mutation;
- world failure rolls back the staged Phase transition;
- successful replay reproduces the complete slice;
- no raw pointer, wall-clock time, global tick, or primitive queue is retained.
