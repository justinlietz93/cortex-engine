# QBL Engine CP0–CP5

This repository is the fifth working checkpoint of the low-level QBL primitive engine.

## Working capability

The x86-64 assembly kernel now supports the production-direction transaction:

```text
current custody + retained local Orthad state
    -> self-select one B, Q, or L
    -> mutate custody and the local Orthad descendant in the same call
    -> emit the primitive only in a disposable receipt
    -> retain no flat B/Q/L word
```

Included checkpoints:

- **CP0:** assembly/Rust/C ABI boundary;
- **CP1:** exact balanced refinement;
- **CP2:** non-mutating autonomous primitive inspection;
- **CP3:** atomic assembly-owned primitive mutation;
- **CP4:** optional exact packed-word oracle for tests and research traces;
- **CP5:** transient primitive mutation of the recovered active-axis Orthad state.

There are no crates.io dependencies. The assembly performs no allocation or syscalls.

## CP5 retained local-axis representation

The recovered active-axis value is represented exactly as

```text
a = i^phase_quadrant * origin_product / current_product
```

This is equivalent to the recovered local mutation kernel:

```text
B: a -> a*u/(u+v)
Q: a -> i*a
L: latch a and open a new identity axis
```

`origin_product` is fixed when an axis opens. `current_product` follows the carried pair product under `B`. `Q` advances the phase quadrant. `L` marks the completed axis immutable and appends a new active identity axis.

The representation avoids rescanning or retaining the literal primitive word. The transition receipt may be erased immediately after the call.

## Canonical first-domain result

```text
observed test prefix = BQQBBBQBQBBQBBL
```

After the first `L`:

```text
axis 0: latched, phase=1, origin=1, current=4895
        value = i/4895
axis 1: active, phase=0, origin=4895, current=4895
        value = 1
```

The prefix above is produced only for testing. It is not an input to later evolution and is not part of CP5 authoritative state.

## Native build

Requirements: x86-64 Linux, a C11 compiler, GNU-compatible assembler, `make`, `nm`, `objdump`, and `ar`.

```bash
make check
make sanitizer
make cli
make library
make benchmark
```

On systems where LeakSanitizer is unavailable or unstable:

```bash
make sanitizer ASAN_OPTIONS=detect_leaks=0
```

## Usable commands

```bash
./build/qbl-cli orthad-trace 15
./build/qbl-cli orthad-trace 64
./build/qbl-cli record-trace 15   # optional CP4 oracle only
```

`orthad-trace` prints the primitive prefix for observation, then prints the retained axes. The printed prefix is not fed back into the kernel.

## Tests added in CP5

- assembly/reference differential checks over 55,800 coherent local-Orthad states;
- exact first-`L` latch at `i/4895`;
- exact 64-transition continuation without a stored word;
- optional trace corruption has no effect on authoritative evolution;
- a snapshot containing only custody and retained axes resumes identically;
- `ORTHAD_FULL` and `INVALID_ORTHAD` failures mutate nothing;
- all CP0–CP4 regressions remain active.

## Scope boundary

CP5 implements only the canonically recovered **active-axis local kernel**. It does not invent:

- the primary pairing `P_t`;
- the two counter-oriented chart matrices;
- the two directed transfer blocks;
- the all-depth same-tick chart/transfer recurrence;
- a claim that the local axis alone is state-complete for the full Orthad.

Those equations remain not yet recovered or derived in the clean chain. CP5 tests the transient-letter principle on the exact component that is currently available.

## Rust workspace

Rust 1.77+ is intended. The workspace has no third-party packages and invokes the system assembler and archiver directly.

```bash
cargo test --workspace
cargo run -p qbl-cli -- orthad-trace 64
```

Rust was unavailable in the packaging environment, so the updated Rust surface is included but not compiled here.

## Key documentation

- `docs/checkpoints/CP5.md`
- `docs/TRANSIENT_PRIMITIVE_ORTHAD_CONTRACT.md`
- `docs/ADR-0028-TRANSIENT-PRIMITIVE-RETAINED-ORTHAD.md`
- `docs/ACCEPTANCE_MATRIX.md`
- `reports/CHECKPOINT_REPORT.md`
