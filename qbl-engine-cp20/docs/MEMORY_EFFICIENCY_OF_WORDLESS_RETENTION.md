# Memory efficiency of wordless retention

## What is removed

CP4's exact trace uses two bits per primitive. Keeping it forever adds:

```text
trace_bytes(t) = ceil(t / 4)
```

That cost is separate from the Orthad. Once the Orthad is authoritative, retaining both is duplicate historical custody.

Examples:

| Primitive transitions | Extra packed-word bytes avoided |
|---:|---:|
| 64 | 16 |
| 1,000 | 250 |
| 1,000,000 | 250,000 |
| 1,000,000,000 | 250,000,000 |

These figures exclude allocator metadata, segment indexes, checksums, file framing, and write amplification that a practical unbounded log would add.

## Current CP6 state size

The fixed-width CP6 file format uses:

```text
snapshot_bytes = 96 + 40 * axis_count
axis_count = A + 1
```

At the tested prefixes:

| Prefix | Axes | Snapshot | Separate CP4 word that is no longer stored |
|---:|---:|---:|---:|
| 15 | 2 | 176 B | 4 B |
| 45 | 3 | 216 B | 12 B |
| 64 | 3 | 216 B | 16 B |

At these short prefixes, the removed word is not a massive amount of memory. The important difference is growth behavior: the redundant word grows on every primitive. A new local axis is retained only on `L`.

## Why it can improve smoothness

Deleting the parallel word removes work from the steady path:

- no symbol append store;
- no word-capacity checks or growth allocation;
- no dirty cache line for the log tail;
- no log pages competing with active state in cache;
- no duplicated bytes during snapshots;
- no later replay scan merely to reconstruct a state that is already retained.

This can reduce latency variance and memory pressure in long sessions. It does not make every individual Orthad mutation cheaper.

## Correct benchmark comparison

The CP5 measurements compare different operations:

```text
recorded-step path: custody mutation + two-bit trace append
Orthad-step path:   custody mutation + exact retained-axis mutation
```

The Orthad path being roughly twice as expensive does not show that discarding the word is expensive. The Orthad work is the required state evolution. A system that retained both would perform the Orthad work and then pay additional logging cost.

CP6 snapshot encoding is also outside the primitive hot path. On the packaging host, a 216-byte transition-45 snapshot encoded or decoded in about 2 microseconds. Save cadence is controlled by world persistence policy, not by primitive selection.

## Boundary on stronger claims

The current local-axis count grows only at domain extension. The completed wide lifted-object and lens/transfer representation may have additional precision and rank growth; its long-run memory cost is now an integration measurement and capacity-planning task, not a mathematical closure condition.

The proved CP6 claim is narrower and sufficient:

> A permanent flat word is redundant for continuation of the recovered retained state, so its linear storage and write traffic can be removed without changing evolution.
