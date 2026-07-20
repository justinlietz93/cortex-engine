# Emergent Local Progression

## Precise wording

The engine does not directly implement relativistic time dilation in CP8.

It implements locally causal progression:

> Objects, interactions, or regions advance only when their local retained state has admitted work. Different local domains may therefore accumulate different amounts of state change over the same host wall-clock interval.

This can produce a time-relativistic experience while remaining an event-driven computation model.

## Efficiency model

A globally ticked world tends toward work proportional to total materialized state:

```text
cost per global tick ~ total world size
```

The intended local model tends toward work proportional to the active causal frontier:

```text
cost per admitted transition ~ active local state + explicit boundary effects
```

CP8 proves independent local commit depth and no-work stability. It does not yet prove an asymptotic complexity bound for a complete streamed 3D world.

## Coherence requirements

Local progression does not mean uncontrolled unsynchronized mutation. Each local cell still requires:

- canonical admitted causes;
- deterministic intent reduction;
- one complete commit boundary;
- explicit cross-cell boundary messages;
- stable persistence identity;
- no partial publication.

## Rendering

Rendering may interpolate or extrapolate visible motion between authoritative local commits. A render frame has no authority to advance Phase state.
