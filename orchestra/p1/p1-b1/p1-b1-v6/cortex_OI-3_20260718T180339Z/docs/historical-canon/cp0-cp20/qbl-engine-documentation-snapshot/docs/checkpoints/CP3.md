# Checkpoint CP3: Atomic primitive custody transition

## Status

Accepted implementation checkpoint, subject to reproduction on the target Acer hardware and Rust-toolchain execution.

## Purpose

CP3 turns the accepted CP2 admission result into exactly one state mutation in x86-64 assembly.

The kernel begins from the complete fixed-width custody state

```text
(u, v, A, k, quarter_turns)
```

and derives exactly one primitive under

```text
B > Q > L
```

No primitive letter is supplied by the caller.

## Included behavior

- exact validation of the retained fixed-width state;
- exact CP2 admission law;
- one assembly-owned `B`, `Q`, or `L` mutation;
- exact quarter-turn count rather than floating phase;
- before/after transition receipt;
- all-or-nothing mutation on every represented failure;
- differential C and Rust references;
- canonical first-domain execution;
- explicit negative control against a forced transition at step 64.

## Primitive mutations

```text
B:
    (u,v) := (v,u+v)
    A, k, quarter_turns unchanged

Q:
    k := k+1
    quarter_turns := quarter_turns+1
    u, v, A unchanged

L:
    A := A+1
    k := 0
    u, v, quarter_turns unchanged
```

`L` carries the pair and phase. It is not a periodic machine carry.

## Atomicity contract

On `QBL_STATUS_OK`:

- exactly one primitive has executed;
- `state_changed == 1`;
- both state and receipt contain the completed transition.

On every nonzero status:

- the custody state is byte-for-byte unchanged;
- the transition receipt is byte-for-byte unchanged.

This is function-level transactional atomicity. It is not a claim of crash atomicity or concurrent lock-free publication.

## Canonical acceptance trace

Starting from

```text
A=0, q=(1,1), k=0, quarter_turns=0
```

the first 15 transitions are

```text
BQQBBBQBQBBQBBL
```

After transition 15:

```text
A=1
q=(55,89)
k=0
quarter_turns=5
```

Transition 16 is `B`, producing `(89,144)`.

## No-cadence acceptance control

The exact 64-transition prefix is

```text
BQQBBBQBQBBQBBLBQBQBBQBQBBQBQBQBBQBQBBQBQBBBLQBQBBQBQBBQBQBBQBQB
```

The only `L` transitions in this prefix occur at positions 15 and 45.

Transition 64 is `B`, leaving

```text
A=2
q=(63245986,102334155)
k=8
quarter_turns=24
```

A test that forces `L` or any special action at transition 64 is invalid.

## Excluded behavior

CP3 does not yet:

- retain `W` inside assembly state;
- use wide limb arithmetic;
- implement the primary pairing or Orthad blocks;
- implement terminal projection;
- determine when a game-world cause admits a primitive transition;
- introduce any clock, cadence, macro selector, or halt rule.

## Acceptance evidence

- CP0 and CP1 regression suites pass;
- CP2 regression suite passes;
- 386,880 exhaustive CP3 states match the independent reference;
- 250,000 generated CP3 states match the independent reference;
- inspection and mutation agree across the canonical 64-prefix;
- GCC, Clang, ASan, UBSan, object audit, and static analysis pass;
- the executed notebook closes all declared finite claims.

## Next checkpoint

CP4 adds exact packed primitive-word retention. The word append and the state transition must commit together, and word-capacity failure must leave both unchanged.
