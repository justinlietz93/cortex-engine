# Impure completion admission stream

Asset loading is necessarily performed by an impure shell. Filesystems,
decoders, operating-system queues, and device transfers do not complete on a
schedule controlled by the deterministic simulation.

The correction is not to hide that nondeterminism. It is to make its result an
explicit causal input.

```text
StreamRequest(effect_id, source_version, asset, version, variant)
    -> shell performs I/O
    -> Completion(effect_id, asset, version, variant, result, hash, bytes)
    -> deterministic admission
```

## Request custody

A completion can only be admitted when its `effect_id` refers to a previously
registered CP13 `StreamRequest`. The deterministic core already retains the
request's source-region and source-cell versions, so it does not trust the shell
to restate them.

## Stable data only

The admitted record keeps stable semantic identity:

- asset key;
- content version;
- variant;
- result;
- content hash;
- byte length.

The actual bytes, mapped address, file descriptor, GPU resource handle, and
physical completion time remain outside this state. A later consumer resolves
the stable content identity through the shell-owned residency table.

## Arrival order is input, not time

The order in which completions arrive is retained because it can affect which
local causes become available first. This order is not promoted into a global
simulation tick. It is merely the ordered input history of one bounded
completion stream.

Separate regions or streaming channels may retain separate streams with equal
local admission IDs. Cross-stream ordering is introduced only by an explicit
higher-level causal transaction.

## Replay

A replay run reconstructs the registered requests and feeds the admitted
completion records in their original stream order. Each replay record must:

1. carry the next expected stream-scoped admission ID;
2. refer to an outstanding request;
3. match its stable asset identity and inherited source version;
4. fit within caller-provisioned journal capacity.

A violation leaves the stream unchanged.

## Authority boundary

An admitted completion is still not a world mutation. It is a validated input
record that a later local transaction may consume. The mapping from completion
to world intent remains typed and explicit. Neither success nor failure of an
asset load selects `B`, `Q`, or `L`.
