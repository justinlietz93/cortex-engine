# ADR-0033: Caller-provisioned wide Phase state

## Decision

Use a fixed maximum multi-limb carrier with a caller-controlled active limb
limit. Assembly performs no allocation. Provisioning demand is advisory and
occurs before any authoritative commit.

## Rationale

A representation overflow must never alter primitive selection. Returning a
precise demand allows Rust or the surrounding engine to reserve capacity and
retry without duplicating Phase, Orthad, world, or frontier mutation.

## Consequences

- deterministic resource requirements;
- bounded stack and inline storage for CP11;
- no allocator or system call in the assembly kernel;
- u64 fast path remains available;
- future profiles may raise the limb ceiling without changing QBL semantics.
