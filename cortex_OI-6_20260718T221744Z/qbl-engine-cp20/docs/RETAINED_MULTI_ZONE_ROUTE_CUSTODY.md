# Retained multi-zone route custody

CP18 generalizes the CP16 pair handoff and CP17 evict/restore round trip into a
bounded route of two to four independently retained zone cells.

## State boundary

Each route slot contains exactly one of:

- a resident wide Phase/world cell; or
- the exact CP12 wordless snapshot and its validation receipt.

The active slot must remain resident and contains the sole zone-local actor for
the stable traveler identity. Empty nonactive slots may be evicted independently.

## Handoff law

A handoff is admitted only when:

- the destination is adjacent in route order;
- both source and destination are resident;
- both expected local commit IDs match;
- the active source owns the actor;
- the handoff cause is new.

The source and destination each run their own `X_t -> B|Q|L` decision. The route
coordinator never supplies, queues, or interprets either primitive. Both staged
Phase/world transitions publish together or neither publishes.

## Persistence law

Eviction is legal only for an empty nonactive slot. Restore validates checksum,
zone key, local commit ID, Phase fingerprint, and world fingerprint before the
slot becomes resident. Eviction and restore have no simulation authority.

## Demonstrated CP18 path

```text
A(active) -- B(resident) -- C(resident)
C evicted
A -> B atomic handoff
B advances locally while C is nonresident
C restored exactly
B -> C atomic handoff
A and B evicted independently
C continues locally as the sole resident route member
```

The active work remains proportional to the local frontier. There is no global
simulation cadence, no external primitive dispatcher, and no persistent
primitive word.
