# Primitive admission contract

## Authority

Primitive admission is determined from retained custody state. There is no external selector and no time-based schedule.

The CP2 u64 inspection profile carries:

```text
q = (u,v)
domain A
local position k
exact quarter-turn count
```

The global position `j` is derived and is not independently mutable.

## Validation

A state is accepted for inspection only when:

```text
1 <= u <= v
A <= 59
k < 6 * 2^A
```

Domain 59 is the largest profile whose maximum derived `2j` capacity exponent fits in `u64`. This is a metadata-profile limit, not a mathematical limit of QBL custody.

## Derived address

```text
N(A)       = 6 * 2^A
j_start(A) = N(A) - 5
j           = j_start(A) + k
```

The capacity is represented exactly as a power-of-two exponent:

```text
e(j) = 1      when j = 1
e(j) = 2      when j = 2
e(j) = 2j     when j >= 3
Delta(j) = 2^e(j)
```

The kernel compares exact 128-bit products against this descriptor. It does not compute or truncate `Delta` into a machine word.

## Priority and predicates

### Nonterminal position

When `k < N(A)-1`:

```text
candidate = (v, u+v)
CanB      = candidate.u * candidate.v <= Delta(j)
CanQ      = true
```

Selection:

```text
if CanB: B
else:    Q
```

### Final position

When `k = N(A)-1`:

```text
CanB = u*v < Delta(j)
CanQ = false
```

Selection:

```text
if CanB: B
else:    L
```

This final-position predicate is load-bearing. It admits the crossing from `(34,55)` to `(55,89)` even though the child product exceeds 4096.

## Representation failure

A machine-width failure is not a mathematical primitive block.

If `B` is mathematically admitted but `(u+v)` cannot be represented in the current pair profile, inspection returns:

```text
QBL_STATUS_NEEDS_WIDE_PAIR
```

It does not select `Q` or `L` as a substitute.

If `B` is already provably blocked from the current retained product, the kernel may select `Q` or `L` without materializing the overflowing candidate.

## Atomicity

On every non-OK status:

```text
input state unchanged
output record unchanged
```

On success, the complete inspection record is committed in one final copy.

## Exclusions

CP2 contains no:

- `R/S/T` macro grammar;
- fixed window;
- tick cadence;
- host-supplied next letter;
- mutation of custody state;
- history compression;
- projection or readout law;
- Orthad approximation.
