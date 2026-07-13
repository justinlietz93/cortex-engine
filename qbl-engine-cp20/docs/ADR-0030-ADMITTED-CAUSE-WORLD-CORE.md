# ADR 0030: Admitted-Cause World Core Before Primitive Coupling

## Status

Accepted for CP7.

## Context

The engine now has an exact assembly-owned QBL custody transition, recovered local-Orthad mutation, and wordless persistence. It still needs a world-data layer for objects, identity, conflict handling, and atomic mutation.

The existence of an executable primitive law does not by itself establish when a world transition should admit a primitive step or how that step should map to world work. Equating host ticks with primitive transitions would reintroduce the rejected scheduler error.

## Decision

Build the world core independently around explicit admitted causes and typed mutation intents.

The world core:

- owns one fixed-capacity zone;
- canonicalizes causes and intents;
- validates the complete transition before mutation;
- commits accepted state atomically;
- does nothing when no cause exists;
- exposes an inert world-level Xi port until the admission/mapping law is derived.

The QBL/Orthad kernel remains separate and retains its own autonomous primitive-selection authority.

## Consequences

### Positive

- world storage and commit machinery can mature without semantic invention;
- host cadence cannot create fake primitive history;
- primitive and world authority remain separable for the CP8 transaction proof;
- failed world validation cannot partially mutate object state;
- deterministic replay has an explicit causal boundary.

### Cost

CP7 does not yet demonstrate a coupled world-plus-Orthad transaction. That is the next integration problem, and it requires an explicit admission cause rather than automatic per-tick advancement.
