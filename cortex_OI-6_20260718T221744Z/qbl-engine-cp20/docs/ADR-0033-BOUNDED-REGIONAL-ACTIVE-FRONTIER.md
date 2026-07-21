# ADR-0033: Bounded regional active frontier

## Status

Accepted for CP10 validation.

## Context

CP8 proved one local Phase/world transaction. CP9 proved atomic coordination of
two cells. Open-world simulation requires interactions involving more than two
participants without returning to a world-wide simulation tick.

## Decision

Introduce a Phase Calculus-specific regional owner with a bounded participant
frontier. The region:

- validates all participant versions before staging;
- canonicalizes participants by zone key;
- stages complete local Phase/world cells;
- publishes every participant or none;
- leaves nonparticipants untouched;
- records only a coordinator-scoped commit ID and disposable receipt.

Each local cell remains solely responsible for autonomous `B > Q > L` selection.

## Rejected alternatives

### Global causal tick

Rejected because unrelated cells would advance or synchronize without admitted
local work.

### Coordinator primitive dispatch

Rejected because it violates autonomous primitive custody.

### Clone only the first successful participant

Rejected because later participant failure would expose partial cross-cell
mutation.

### Dynamic allocation inside the native transaction

Rejected for the v0 hot path. The native region and staging array are fixed
capacity.

## Consequences

- regional interactions can involve a bounded active subset;
- inactive cells incur no transition work;
- stale and fault paths are transactionally clean;
- independent frontiers may proceed without a world-wide barrier;
- larger and parallel frontiers require later ownership and worker-runtime work.
