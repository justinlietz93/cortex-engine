# Wide retained-storage contract

The fixed u64 path remains the common fast path. When the next lawfully selected
`B` requires another pair limb, the wide kernel returns an advisory demand:

```text
required_pair_limbs
provisioned_pair_limbs
primitive_would_be = B
reason
```

The demand is not retained Phase state. On that return:

```text
custody unchanged
Orthad unchanged
world unchanged
local commit ID unchanged
regional coordination ID unchanged
primitive not consumed
```

The caller may provision the requested capacity and retry the same admitted
cause. The kernel reevaluates the same state under `B > Q > L` and commits the
primitive exactly once.

The four-limb ceiling is a CP11 machine profile. `WIDE_EXHAUSTED` means that a
larger retained carrier is required; it is not an intrinsic QBL halt.
