# No Fixed Cadence Lock

## Settled law

The primitive kernel has no clock, periodic carry, tick horizon, or special transition number.

The following are forbidden inputs to primitive selection:

```text
host frame number
elapsed time
primitive transition count
transition_count mod 64
fixed W
RST block position
externally supplied word
```

## Meaning of 64 in this repository

Occurrences of `64` may lawfully mean:

- the Domain-0 capacity `Δ(3)=64`;
- 64-bit machine storage;
- a test prefix containing 64 derived transitions;
- an ABI offset or test bound.

None means “carry at step 64.”

## Executable negative control

From the canonical initial state, transition 64 is `B`, not `L`:

```text
transition 64:
    primitive = B
    A = 2
    q = (63245986,102334155)
    k = 8
    quarter_turns = 24
```

The `L` transitions before it are at exact prefix positions 15 and 45, each derived from its own saturated retained state.

## Terminology

Use:

```text
L transition
pair and phase carry through L
retained-state continuation
```

Do not use:

```text
64-step carry
periodic carry
window carry
scheduler carry
```
