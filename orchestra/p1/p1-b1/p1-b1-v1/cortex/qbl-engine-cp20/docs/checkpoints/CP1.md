# CP1: Exact balanced-refinement kernel

## Status

Complete on the native x86-64 validation surface.

## Purpose

Implement the exact primitive refinement operation:

```text
B(u,v) = (v,u+v), where 1 <= u <= v
```

without yet introducing primitive admission or selection.

## Included behavior

- x86-64 assembly `qbl_b_u64`;
- zero-dependency Rust FFI wrapper;
- independent C and Rust reference laws;
- atomic rejection of null, invalid, and overflowing inputs;
- exact Fibonacci-corridor witnesses;
- command-line inspection utility;
- baseline microbenchmark.

## Public interface

```c
uint32_t qbl_b_u64(qbl_pair_u64 *pair);
```

On success, the pair mutates to `(v,u+v)`. On failure, it remains byte-for-byte unchanged.

## Acceptance gate

- `(1,1)` reaches `(55,89)` after nine refinements;
- the next refinement is `(89,144)`;
- 524,800 ordered pairs in `1 <= u <= v <= 1024` agree with the reference implementation;
- the u64 corridor allows exactly 91 successful refinements before checked overflow;
- overflow and invalid-state failures are atomic;
- the verification notebook passes all exact claims and negative controls.

## Known limitation

This is only `B`. It does not decide whether `B` is currently admissible. CP2 adds the capacity and phase-position predicates before CP3 implements the complete one-step custody law.
