# ADR 0008: Versioned Checkpoints, Generative Lineage, Journal, and Replay

## Status
Proposed

## Context

The world must retain permanent consequences, support debugging, recover from crashes, and eventually permit synchronization. Raw memory dumps are attractive for fixed arrays, but the current connectome contains vectors, nested vectors, sets, and architecture-dependent Rust container state. Raw dumps cannot serve as the complete durable format.

Xi also creates an opportunity that ordinary snapshot-only persistence misses. A large amount of base world structure can be regenerated if its Xi semantic version, generative phase address, spatial address, world root, and content-rule version are preserved. Permanent consequences still require explicit storage, but unchanged generated substrate does not need to be duplicated indefinitely.

## Decision

Persist the world through four coordinated layers:

1. versioned checkpoints of canonical authoritative state;
2. an append-only ordered journal of external inputs and accepted nondeterministic decisions;
3. Xi generative lineage records for reconstructable base world content;
4. per-tick canonical state hashes and explicit schema migrations.

Model durable zone state as:

```text
materialized zone = regenerable base + persistent mutation overlay + causal subsystem state
```

Use raw memory copying or memory mapping only for pointer-free, fixed-layout packed blocks whose schema, endianness, alignment, and version are explicit.

## Invariants

- Durable records have fixed endianness and explicit field encoding.
- Container iteration is canonicalized before serialization.
- Every checkpoint records tick, schema versions, subsystem versions, content/config hashes, Xi ABI version, Xi semantic version, and phase-route version.
- A replay either reproduces the expected hash or reports the first divergent tick.
- Partial writes are detectable.
- Migration never silently discards causal state.
- Generated base content is reconstructable from a complete `GenerationReceipt`.
- Player-caused, simulation-caused, and accepted emergent deviations are never discarded merely because their original substrate is regenerable.
- Xi is not treated as a substitute for stored history.

## Detailed design

A checkpoint includes:

- file magic and format version;
- engine build compatibility range;
- world root and configuration hash;
- tick ID;
- zone directory;
- packed entity and field blocks;
- persistent mutation overlays;
- Xi current state, initial state identity, ABI version, and semantic version;
- phase route-table version and content-rule versions;
- generation receipts for materialized generated regions;
- connectome state if causal;
- deterministic auxiliary streams;
- final content hash.

A generation receipt contains enough information to reconstruct the unchanged base of a region:

```rust
pub struct GenerationReceipt {
    pub generator_version: u32,
    pub xi_semantic_version: u32,
    pub world_root: [u8; 32],
    pub phase_address: XiPhaseAddress,
    pub zone: ZoneId,
    pub content_rules_hash: [u8; 32],
}
```

The exact record may be smaller after range analysis. The invariant is semantic completeness, not this exact byte shape.

Journal records are length-prefixed and checksummed. The system can scan to the last valid record after a crash.

Replay modes:

- **verify**: recompute and compare every tick hash;
- **inspect**: emit Xi phase frames, lane activation, accepted intents, and subsystem metrics;
- **bisect**: locate the first divergence between two runs;
- **upgrade**: migrate a checkpoint and verify semantic invariants;
- **regenerate**: reconstruct base zones from generation receipts and compare canonical hashes;
- **compact**: fold stable overlay history into a new checkpoint without changing semantic state.

## Consequences

### Benefits

- Long-lived worlds survive code evolution.
- Divergence becomes localizable.
- Checkpoints remain portable and inspectable.
- Xi can reduce storage of unchanged generated substrate while preserving exact lineage.
- Packed zone blocks can load through direct reads, `memcpy`, or mapping when compatible.
- Future networking can build on the same ordered input and generation-receipt model.

### Costs and risks

- Schema maintenance is permanent work.
- Generator versioning becomes part of save compatibility.
- Full connectome persistence may be large if representation remains pointer-rich.
- Journaling every accepted fine-grained intent may require batching or compression.
- Regeneration errors can masquerade as migration errors unless base and overlay hashes are separated.

## Alternatives considered

### Raw process memory image

Rejected as the durable format because addresses, padding, container internals, and code versions are unstable.

### Store every generated cell permanently

Deferred as a fallback. It is simpler, but discards Xi's ability to reconstruct unchanged generative substrate and increases save size with world extent.

### Recompute the complete world from Xi alone

Rejected because permanent consequences, external inputs, connectome state, and accepted emergent changes are causal history, not procedural decoration.

### Save only high-level player actions

Rejected because any non-recomputed causal subsystem decision would be lost.

### Save every full state every tick

Rejected because storage and write bandwidth scale poorly.

## Verification gate

- Checkpoint plus journal reproduces all tick hashes.
- Regenerated base plus mutation overlay reproduces the materialized zone hash.
- Truncated journal recovery is tested.
- Corrupt records fail clearly.
- At least one schema migration fixture is maintained.
- Replay can identify the first divergent tick.
- Generator version mismatch fails explicitly or invokes a named migration.
- Compatible packed blocks demonstrate direct load without pointer fix-up.

## Revisit triggers

- World state proves small enough for simpler copy-on-write full snapshots.
- Generator evolution makes long-term regeneration more expensive than storing base blocks.
- A distributed architecture requires chunked or content-addressed checkpoint storage.
