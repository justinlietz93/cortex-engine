# World-Core Skeleton Contract

## 1. Authority

`WorldCore` is the only owner of the materialized zone and object stores. Producers submit immutable causes and fixed mutation intents. The validator decides whether a complete transition may commit.

An intent is not a direct write.

## 2. Admitted causes

A world transition requires at least one explicit cause:

- ordered external input;
- domain-local integration work;
- boundary message;
- retained unfinished work;
- lawful subsystem event.

No cause means no authoritative transition. An intent without a cause is a fault.

Host service frequency and render frequency are not causes.

## 3. Canonical order

Causes and intents are ordered lexicographically by semantic fields:

```text
lane_rank
subsystem_rank
source_zone
source_object
source_sequence
kind
```

Pointer address, producer execution order, and input slice order have no authority.

## 4. Fixed storage

The Rust production skeleton uses const-generic fixed capacities. It performs no heap growth during a transition. Scratch storage is provisioned by the caller and reused.

The locked v0 alias is:

```text
objects: 2,048
lookup buckets: 4,096
```

Tests use smaller profiles with the same semantics.

## 5. Identity

Each object has:

- a stable nonzero `ObjectKey` allocated in canonical commit order;
- a local `ObjectHandle { slot, generation }`.

Slot allocation selects the lowest free slot. Despawn increments the slot generation before reuse. A stale handle can never resolve to the new object occupying that slot.

## 6. Reducers

### Lifecycle

One lifecycle operation is allowed per object per transition. Lifecycle conflicts with every independent write to the same object.

### Exclusive

Zero or one writer is legal. Multiple writers produce a transition fault. There is no last-writer-wins policy.

### Additive

All health deltas accumulate in a wide signed domain. The final value is saturated once to `u16`. Per-intent saturation is forbidden.

## 7. Capacity behavior

A spawn in a full zone is an explicit request rejection:

- the admitted transition may still commit;
- the request is counted as rejected;
- no slot is modified;
- no `ObjectKey` is consumed.

Mutation-buffer overflow, invalid encoding, stale identity, reducer conflict, and arithmetic overflow are hard faults. A hard fault leaves all world state unchanged.

## 8. Diagnostic fingerprint

CP7 includes an exact FNV-1a-based 64-bit diagnostic fingerprint for regression tests. It is not represented as the canonical world persistence hash.

The v0 architecture specifies BLAKE3-256 for the final canonical world hash. That implementation is deferred rather than silently replaced by the diagnostic fingerprint.

## 9. QBL/Orthad boundary

The primitive kernel and wordless Orthad state do not automatically advance with a world transition.

The completed lifted object and Orthad are ready for integration, but CP7 does not define the separate world-level admission relation or the mapping from an Orthad mutation to domain-specific world intents. The historical inert port prevents accidental scheduler coupling until an explicit versioned integration contract is installed.
