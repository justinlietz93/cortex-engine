# CP2: Primitive admission inspection

## Status

Accepted.

## Purpose

Make the complete `B > Q > L` admission law executable without mutating custody state.

CP2 is an inspection checkpoint. It answers:

```text
Given this retained state, which single primitive is lawful next, and why?
```

It does not yet execute `Q` or `L`, append history, or commit a full custody transition.

## Included behavior

- `N(A) = 6 * 2^A`
- `j_start(A) = N(A) - 5`
- `j = j_start(A) + k`
- `Delta(j) = 2^e`, where:
  - `e = 1` for `j = 1`
  - `e = 2` for `j = 2`
  - `e = 2j` for `j >= 3`
- `CanQ` from domain-local position availability
- nonterminal `CanB` from candidate-pair product
- final-position `CanB` from the current anchor
- deterministic selection of exactly one of `B`, `Q`, or `L`
- exact reason codes
- 128-bit product comparison without materializing large capacities
- explicit refusal when a mathematically admitted `B` cannot fit the u64 pair profile

## Public native interface

```c
uint32_t qbl_inspect_u64(
    const qbl_inspect_state_u64 *state,
    qbl_inspection_u64 *inspection
);
```

The input state is never mutated. The output is committed only when the function returns `QBL_STATUS_OK`.

## Usable commands

```bash
make check
make cli

./build/qbl-cli inspect 0 5 5 34 55
./build/qbl-cli inspect 0 5 5 55 89
./build/qbl-cli inspect 1 0 5 55 89
./build/qbl-cli first-domain-inspect
```

## Exact boundary witnesses

```text
A=0 k=5 q=(34,55)
current product = 1870 < 4096
candidate product = 4895 > 4096
next = B
reason = B_FINAL_CROSSING
```

```text
A=0 k=5 q=(55,89)
current product = 4895 >= 4096
next = L
reason = L_DOMAIN_SATURATED
```

```text
A=1 k=0 q=(55,89)
j = 7
capacity = 2^14 = 16384
candidate = (89,144)
candidate product = 12816
next = B
```

## Acceptance evidence

- CP0 and CP1 native tests remain passing.
- 786,240 exhaustive bounded CP2 states agree with the independent C reference.
- 250,000 deterministic generated states agree with the reference.
- exact first-domain inspection boundary sequence:

```text
BQQBBBQBQBBQBBLB
```

The final `B` is the first state after `L`; CP2 does not yet execute the preceding transitions.

- final-position crossing negative control passes.
- u128 capacity-boundary tests pass at exponents 64 and 128.
- domain 59 is accepted by the u64 metadata profile; domain 60 is rejected.
- failure leaves output unchanged.
- GCC, Clang, AddressSanitizer, and UndefinedBehaviorSanitizer pass.
- assembly object audit reports no undefined symbols, calls, syscalls, or software interrupts.

## Known limits

- pair values are still bounded to `u64`;
- CP2 reports `NEEDS_WIDE_PAIR` rather than changing the lawful primitive when wider arithmetic is required;
- `quarter_turns` is carried in the ABI but is not a primitive selector;
- history is not yet appended;
- `Q`, `L`, and complete atomic stepping remain CP3 work;
- the complete Orthad recurrence was outside CP2 scope; the later completed artifact is ready for exact post-CP20 integration.

## Next checkpoint

CP3 will execute one atomic primitive transition from the accepted CP2 inspection result. It must not reimplement or bypass the admission law in Rust.
