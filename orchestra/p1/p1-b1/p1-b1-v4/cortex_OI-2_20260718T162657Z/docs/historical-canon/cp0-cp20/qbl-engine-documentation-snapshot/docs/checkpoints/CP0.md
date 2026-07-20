# CP0: Build and ABI proof

## Status

Complete in this package for the native C validation surface.

The Rust workspace is supplied but could not be compiled in the packaging environment because `rustc` and `cargo` were unavailable.

## Purpose

Prove that a narrow, versioned ABI can cross from orchestration code into an isolated x86-64 assembly object without dependencies or hidden runtime behavior.

## Included behavior

- assembly ABI-version probe;
- assembly-reported pair size, alignment, and field offsets;
- matching C and Rust `repr(C)` definitions;
- object audit for undefined symbols, calls, and system-entry instructions;
- native test and CLI build.

## Excluded behavior

- primitive `B > Q > L` selection;
- complete custody state;
- history storage;
- persistence;
- Orthad mutation;
- world integration.

## Acceptance gate

- ABI version is `0x00010000`;
- pair size is 16 bytes;
- pair alignment is 8 bytes;
- offsets are `u=0`, `v=8`;
- assembly object has no undefined symbols;
- assembly object contains no call or syscall instruction;
- native test binary links and executes.
