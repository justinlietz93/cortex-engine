# Primitive Transition Contract

## Authority

The primitive state alone determines the next letter. The Orthad, caller, host loop, game world, and external time source cannot choose, replace, delay, reverse, or veto that letter.

## Function

```c
uint32_t qbl_step_u64(
    qbl_custody_state_u64 *state,
    qbl_transition_u64 *transition
);
```

The buffers must be valid, writable, and non-overlapping.

## Input state

```c
typedef struct qbl_inspect_state_u64 {
    uint64_t u;
    uint64_t v;
    uint64_t domain;
    uint64_t local_position;
    uint64_t quarter_turns;
} qbl_custody_state_u64;
```

`global_position` is derived from `(domain, local_position)` and is not independently mutable.

`quarter_turns` is exact carried phase in units of `π/2`. It is not reduced modulo four.

## Selection

```text
if CanB(state):
    B
elif CanQ(state):
    Q
else:
    L
```

Selection has no step-number input.

## Receipt

The receipt records:

- selected primitive and exact admission reason;
- before and after phase-position capacities;
- before and after global positions;
- before and after capacity exponents;
- exact 128-bit before and after pair products.

The receipt is diagnostic retained evidence. It cannot influence selection.

## Error interpretation

```text
NULL
    Missing required buffer.

INVALID_PAIR
    Pair violates 1 <= u <= v.

INVALID_STATE
    Local position is outside the represented domain, or exact aliasing was supplied.

DOMAIN_RANGE
    The fixed-width profile cannot derive the required domain coordinates.

NEEDS_WIDE_PAIR
    B is mathematically admitted but u64 pair storage cannot represent its child.

OVERFLOW
    An exact carried counter required by the selected primitive cannot advance.
```

Machine-width failure is never reinterpreted as `B` blocking, `Q` becoming admissible, `L`, mathematical saturation, or halt.

## Operation invariants

| Primitive | Changes | Preserves |
|---|---|---|
| `B` | `u,v` | `A,k,quarter_turns` |
| `Q` | `k,quarter_turns` | `u,v,A` |
| `L` | `A,k` | `u,v,quarter_turns` |

## Transaction boundary

All validation, selection, arithmetic, and receipt derivation complete in temporary storage. Caller-owned state is written only on success.
