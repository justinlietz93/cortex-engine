# Local-Causal Phase World Transaction Contract

## Authority

The engine is specialized for Phase Calculus. It does not expose an interchangeable physics-kernel interface.

The authority order inside a coupled cell is:

```text
admitted local cause
    opens one transaction boundary

QBL custody state
    self-selects B, Q, or L

retained local Orthad
    receives the same transient primitive

world core
    canonicalizes and commits typed world intents
```

The cause does not select the primitive. The primitive does not define the meaning of a world intent.

## State

A CP8 cell contains:

```text
PhaseLocalState
    u, v
    domain
    local phase position
    exact quarter-turn count
    active and latched local Orthad axes

WorldCore
    zone identity
    stable object identities
    component storage
    accepted local commit identifier
```

It does not contain:

```text
a primitive word
a global tick
a frame number
a wall-clock deadline
a per-primitive gameplay dispatch table
```

## Commit law

Let `P` be the retained Phase state and `G` the local game-world state.

For admitted work `C,I`:

```text
P' = one autonomous QBL/Orthad mutation staged from P
G' = canonical world transaction evaluated from G, C, and I

commit (P',G') only when both operations succeed
```

Failure laws:

```text
Phase failure:
    retain (P,G)
    do not invoke world commit

World failure:
    discard staged P'
    retain (P,G)

No work:
    retain (P,G)
```

## Primitive receipt

The successful receipt may state whether the autonomous primitive was `B`, `Q`, or `L`. The receipt is diagnostic and disposable.

Production code must not branch on that primitive to assign world meaning. In particular, these substitutions are forbidden:

```text
B = movement
Q = rotation
L = spawn
```

## Locality

The cell is a bounded local causality domain, not the whole world. It may later represent an object, interaction cluster, field patch, or streamed region.

Multiple cells may advance independently. Cross-cell effects require explicit boundary causes and are not implicit shared ticking.
