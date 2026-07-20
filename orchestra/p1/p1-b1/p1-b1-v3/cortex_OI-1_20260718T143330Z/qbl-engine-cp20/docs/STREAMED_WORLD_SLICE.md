# Narrow playable streamed-world slice

CP15 closes one deterministic asynchronous loop without creating a central
scheduler or granting the I/O shell authority over simulation.

## Transaction sequence

```text
explicit bootstrap cause
    -> stage local wide Phase/Orthad mutation
    -> stage actor spawn
    -> commit both
    -> emit version-tagged stream request
    -> register request at impure completion boundary

shell completion
    -> validate registered request identity
    -> append scoped completion record
    -> no Phase or world mutation

explicit activation cause + exact ready completion
    -> verify completion source equals current local source
    -> stage local wide Phase/Orthad mutation
    -> stage actor kinematics replacement
    -> commit both or neither
```

## Authority split

The completion record proves that stable content identified by asset key,
content version, variant, hash, and byte length became available. It does not
mean the world must mutate.

Activation requires a separate admitted gameplay cause. The local QBL state then
selects its own primitive. The completion record neither contains nor dispatches
`B`, `Q`, or `L`.

## Staleness

The stream request retains the exact source-region and source-cell version that
emitted it. Activation is permitted only when all source fields still match:

```text
region key
region coordination ID
zone key
local commit ID
Phase fingerprint
world fingerprint
```

An unrelated local commit makes the prior completion stale for that activation
transaction. The stale completion remains evidence of I/O completion, but it
cannot mutate the advanced simulation state.

## Failure and retry

A world validation failure occurs after the next Phase transition has been
staged, but before publication. The complete slice remains unchanged, including:

- Phase custody;
- retained Orthad axes;
- actor state;
- effect and completion streams;
- consumed-completion marker.

The same admitted completion may therefore be retried with a valid explicit
activation cause.

## Scope

This is a data and causality slice, not a renderer or full game. The actor spawn,
asset request, completion, and movement activation form the smallest executable
workflow that demonstrates streamed open-world causality end to end.
