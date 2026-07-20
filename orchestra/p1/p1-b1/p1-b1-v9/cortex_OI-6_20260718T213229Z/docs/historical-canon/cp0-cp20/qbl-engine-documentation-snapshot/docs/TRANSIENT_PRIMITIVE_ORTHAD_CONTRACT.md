# Transient Primitive / Retained Orthad Contract

## Authority

The current custody state self-selects one primitive. The same primitive immediately mutates the retained geometry. The primitive has no authority after that atomic mutation commits.

## Transaction

```text
input:
    current custody coordinates
    retained Orthad-local axis state

inside one call:
    derive B, Q, or L
    mutate custody
    mutate the recovered active-axis state
    latch/extend on L
    publish an observational receipt

retained output:
    updated custody
    updated axes

not retained:
    primitive letter
    word prefix
    rolling operation counts as a substitute for geometry
```

## Exact local representation

For an active axis:

```text
a = i^p * O/C
```

where:

- `p` is the phase quadrant;
- `O` is the pair product when the axis opened;
- `C` is the current carried pair product.

For `B:(u,v)->(v,u+v)`:

```text
C' = v(u+v)
a' = i^p O/C' = a*u/(u+v)
```

For `Q`:

```text
p' = p+1 mod 4
```

For `L`:

```text
old axis -> latched
new axis -> O=C=carried pair product, p=0, value=1
```

## Atomicity

Every nonzero status leaves custody, all writable axis entries, axis count, and receipt unchanged.

## Optional trace

A packed word may be generated in a separate verification run. It is not accepted as input to `qbl_step_orthad_local_u64`, and changing it cannot alter the authoritative state or its future.

## Formal boundary

This contract covers only the recovered active-axis kernel. It does not specify the missing primary relation, opposed chart blocks, or directed transfers.
