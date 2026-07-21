# 07 — Environment Specification

## Target execution environment

**Evidence class: CURRENT-CANON RESULT.** The final CP20 validation was run from:

```text
/media/justin/IronWolf/git/cortex/qbl-engine-cp20
```

The target machine is the user's Acer Aspire A315-24P running Linux on x86-64. The pasted CP20 validation log records complete native, sanitizer, Cargo, CLI, and benchmark success. Exact target compiler version strings were not included in the pasted log.

## Packaging-host environment retained in CP20

```text
machine=x86_64
gcc=gcc (Debian 14.2.0-19) 14.2.0
clang=clang version 17.0.0
binutils=GNU assembler (GNU Binutils for Debian) 2.44
python=Python 3.13.5
rustc=UNAVAILABLE
cargo=UNAVAILABLE
lean=UNAVAILABLE
```

**Evidence class: CURRENT-CANON RESULT.** Packaging-host native checks passed, while Rust target evidence came from the Acer validation.

## Build surface

```bash
make clean
make check
make sanitizer
make analyze
make benchmark
cargo test --workspace
cargo run -p phase-multigraph-cli -- demo
cargo run -p phase-multigraph-cli -- disjoint
cargo run -p phase-multigraph-cli -- provision
```

Preferred complete target command:

```bash
chmod +x scripts/validate_cp20_target.sh
./scripts/validate_cp20_target.sh
```

## Dependency policy

**Evidence class: CURRENT-CANON RESULT.** The Rust workspace has no crates.io dependencies. The kernel assembly is allocation-free and has no undefined external calls or syscalls. Rust is used for orchestration, FFI, persistence, testing, and command-line tools. Native C reference implementations and tests remain authoritative differential surfaces.

## Exact primitive constants and laws

```text
N(A) = 6 * 2^A
j_start(A) = 1 + 6 * (2^A - 1)
j = j_start(A) + k
Delta(1) = 2
Delta(2) = 4
Delta(j) = 2^(2j), j >= 3
priority = B > Q > L
first word = BQQBBBQBQBBQBBL
first floor pair = (55, 89)
first floor product = 4895
```

```text
B(u,v) = (v, u+v) for ordered u <= v
Q: theta += pi/2; k += 1
L: A += 1; k = 0; q and theta carry; L adds no quarter turn
```

## Implemented semantic boundaries

- Local work advances only from an admitted cause.
- One accepted local transaction stages one autonomous Phase/Orthad step and one world update.
- Publication is all-or-nothing at the relevant local, pair, or frontier scope.
- Effects and completions are version-tagged and observational until an explicit gameplay cause is admitted.
- Residency operations do not advance simulation.
- Graph claims arbitrate bounded work but do not dispatch primitives.
- Work scales with the active frontier, not total retained world size.

## Persistence and ABI state

**Evidence class: CURRENT-CANON RESULT.** `phase_cell_snapshot_v1` is the strongest compatibility candidate. It is versioned, little-endian, checksum-protected, structurally validated, cross-language fixture-tested, corruption-tested, and continuation-tested.

**Evidence class: PROVISIONAL.** Do not freeze every v0 in-memory effects, completion, route, graph, or claim struct as public ABI before layout, platform, enum-extension, symbol-visibility, and compatibility review.

## Performance snapshot: final Acer CP20 run

| Surface | Result |
|---|---:|
| Raw assembly `B` | 1.788388 ns |
| Admission inspection | 16.130932 ns |
| Mean custody step | 31.636161 ns |
| Mean local Orthad step | 87.220992 ns |
| Local Phase/world commit | 1.226539 µs |
| Pair commit | 4.783990 µs |
| Four-cell frontier commit | 5.158807 µs |
| Cell snapshot encode, 1552 bytes | 11.327729 µs |
| Cell snapshot decode, 1552 bytes | 11.380329 µs |
| Multi-traveler conflict plus handoff | 17.640067 µs |
| Complete traversal | 31.337402 µs |
| Outbound, evict, restore, return | 44.210709 µs |
