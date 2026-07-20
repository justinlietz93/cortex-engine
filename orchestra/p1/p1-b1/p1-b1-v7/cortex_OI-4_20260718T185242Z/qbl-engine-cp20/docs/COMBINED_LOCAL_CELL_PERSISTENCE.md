# Combined local-cell persistence contract

A save unit is one local retained cell:

```text
Wide Phase custody
+ retained local Orthad axes
+ local world state
+ local commit boundary
```

The save unit is not a region and is not the world.

## Included authoritative state

- exact wide pair coordinates;
- domain, local phase position, and carried quarter turns;
- every admitted retained axis through `axis_count`;
- local accepted transition ID;
- local zone identity and schema metadata;
- stable object keys, generations, component payloads, and object count.

## Reconstructed implementation state

- pair-limb provisioning slack;
- unused axis slots;
- world lookup buckets;
- scratch buffers;
- regional coordination receipts.

These are operational structures, not retained history.

## Independent streaming

Saving or loading a cell requires no world-wide pause. A caller may snapshot a
cell at one committed local boundary while disjoint cells continue. The receipt
contains the source zone and local commit ID so later work can reject stale
versions without introducing a global clock.

## Wordless rule

The primitive letter has already mutated the retained Phase/Orthad state before
the local commit. The snapshot stores no flat `B/Q/L` word. Research traces may
remain external verification artifacts and have no continuation authority.
