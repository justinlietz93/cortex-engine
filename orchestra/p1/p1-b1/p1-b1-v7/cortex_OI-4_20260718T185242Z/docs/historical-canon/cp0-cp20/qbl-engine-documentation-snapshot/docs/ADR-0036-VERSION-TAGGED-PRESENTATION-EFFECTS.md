# ADR-0036: version-tagged presentation effects

## Decision

Rendering, audio, and asset-streaming outputs are immutable effect records tagged
with the exact regional and local-cell versions that produced them.

## Consequences

- simulation and presentation may pipeline concurrently;
- stale presentation work is discarded without simulation rollback;
- presentation systems do not need to become QBL or Orthad kernels;
- source versions form a partial-order reference, not a global tick;
- effect queues remain outside authoritative Phase/world snapshots;
- replay can reproduce the logical effect stream when impure completion events
  are included in the admitted input record.

## Rejected

- render frames advancing QBL;
- a global simulation tick carried by every effect;
- raw OS pointers in deterministic effect records;
- stale rendering or audio mutating authoritative state;
- interpreting B, Q, or L as render, audio, or streaming commands.
