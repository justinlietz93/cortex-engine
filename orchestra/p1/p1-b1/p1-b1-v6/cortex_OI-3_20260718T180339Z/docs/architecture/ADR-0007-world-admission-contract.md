# ADR-0007: World admission contract

**Status:** Accepted  
**Date:** 2026-07-18

## Context

The Orthad recurrence is complete. Mapping exact Orthad results into domain
world operations is a separate engine design problem. Treating a primitive
letter as a world command would collapse that boundary.

## Decision

World admission uses versioned mapping policies:

1. A policy reads declared exact queries from one committed Orthad observation.
2. It emits typed candidate world intents, never primitive instructions.
3. Admission validates the external cause, policy version, Orthad version and
   fingerprint, participant versions, capacities, and invariants.
4. World reducers stage and publish the admitted intents atomically.
5. The operation does not advance or mutate Orthad.

Each policy has a stable identifier, explicit input query declaration,
deterministic mapping, replay fixtures, and its own ADR approval. The initial
registry is empty. This ADR establishes the lawful mechanism without inventing
a gameplay meaning for the completed mathematics.

Direct mappings from `B`, `Q`, or `L` to spawn, movement, activation, asset
completion, or another domain action are prohibited unless a future rule change
explicitly establishes them. Host time and scheduling order are never policy
inputs.

## Consequences

- Orthad completion does not pretend that game-domain mappings are already
  defined.
- Cortex can add mappings incrementally without changing the recurrence.
- A stale observation can be retried against a new version without partial
  world publication.

## Verification

- Unknown policy, undeclared query, stale version, altered fingerprint, and
  unregistered cause reject without world or Orthad mutation.
- Replay with the same cause, observation, and policy is byte-identical.
- Permuting irrelevant host execution order does not change admitted output.
- A negative policy that consumes primitive letters directly is rejected.
