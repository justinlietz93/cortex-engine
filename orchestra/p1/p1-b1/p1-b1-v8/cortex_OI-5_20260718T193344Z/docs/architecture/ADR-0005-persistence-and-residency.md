# ADR-0005: Persistence and residency

**Status:** Accepted  
**Date:** 2026-07-18

## Context

CP12 established exact local-cell snapshots and CP17 established independent
residency. The new snapshot must cover the full lifted object without turning
memory presence, cache policy, or replay availability into simulation
authority.

## Decision

The CP12 format is extended with a length-delimited, versioned Orthad block.
The block must contain enough authoritative information to restore every
component of `LiftedState` exactly under ADR-0004. It includes:

- format and rule-lock versions;
- lifted-state version and exact custody state;
- the complete exact word and retained hierarchy needed to reconstruct all six
  components, independent of the later physical storage policy;
- canonical numeric values under ADR-0015 and the ADR-0014 full-state
  fingerprint, plus container integrity checks;
- compatibility metadata needed to reject the wrong cell, rule set, or schema.

Encoding observes one committed lifted-state version. Decoding builds and
validates a candidate before atomic replacement. Existing CP12 snapshots remain
decodable as pre-integration baseline data and require an explicit migration
path before they can become full lifted states.

Residency is an optimization state. Evicting a materialized layer, chart, or
transfer cache does not advance Orthad, change authority, or erase the retained
object. Restoring a snapshot also performs no tick.

This ADR does not choose Fable's Tier 0/1/2 policy.

## Consequences

- Snapshot schema and Orthad rule versions evolve independently but are checked
  together.
- Partial, corrupt, stale, and cross-cell restores fail without mutation.
- Cold-storage and hot-cache policies can evolve without changing recurrence.

## Verification

- Exact round-trip and destroy/load/continue equivalence at every canonical
  checkpoint.
- Restored `OrthadCanonicalV1` bytes and SHA-256 match the pre-save state.
- Backward decoding of frozen CP12 fixtures remains unchanged.
- Corrupt length, version, component, fingerprint, and cell identity fail
  closed.
- Eviction and restore do not alter tick count, state version, or any exact
  query result.
