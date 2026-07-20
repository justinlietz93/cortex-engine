# ADR 0027: Exact packed primitive-word custody

**Status:** Accepted at CP4

## Context

The exact ordered QBL word is part of retained state. A host-collected log is insufficient because it can diverge from the state transition, be truncated, or be reconstructed from an obsolete scheduler. Counts are also insufficient because order is load-bearing.

The primitive kernel must remain assembly-owned and allocation-free. Rust or C may provision memory but may not choose the primitive or append an independently inferred letter.

## Decision

The fixed-width retained state carries a pointer, primitive capacity, and primitive length for a caller-owned packed word buffer.

Encoding is:

```text
00 unused
01 B
10 Q
11 L
```

`qbl_step_record_u64` derives and executes one primitive in assembly, then appends that exact primitive to the next zero slot. State mutation, length advancement, slot update, and receipt publication form one function-level transaction.

The kernel returns explicit word-capacity and word-integrity errors. It never allocates or silently overwrites a live slot.

## Consequences

- Four primitive letters fit in one byte.
- The retained word can be replay-validated from a declared origin.
- A dirty target slot detects several metadata/buffer inconsistencies.
- Buffer growth stays outside assembly.
- Durable crash atomicity remains a persistence-layer responsibility.
- The word remains evidence of evolution and never becomes an external scheduler.

## Rejected alternatives

### ASCII word in authoritative state

Rejected due to fourfold storage cost and no semantic benefit.

### Primitive counts only

Rejected because counts erase order.

### Rolling hash only

Rejected because a hash is not an invertible history certificate.

### Host appends after kernel return

Rejected because host and kernel could commit different histories.

### Caller supplies the next letter

Rejected because the current retained state alone selects `B`, `Q`, or `L`.

### Auto-grow inside assembly

Rejected because allocation policy belongs to the control plane and would add runtime dependencies to the primitive kernel.
