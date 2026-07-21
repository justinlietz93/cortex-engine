# Architecture consolidation plan

## Principle

Preserve CP0-CP20 as an immutable provenance archive. Consolidate only in a new branch and require byte/state equivalence against the accepted checkpoint fixtures before deleting or merging any module.

## Stable core modules

These modules have distinct authority and should remain separate:

- `qbl-abi`: C/Rust layout and status contract.
- `qbl-kernel`: assembly-owned primitive admission and mutation FFI.
- `world-core`: fixed-capacity SoA world state and deterministic reducers.
- `phase-wide`: wide retained Phase/Orthad state and provisioning boundary.
- `phase-cell-persistence`: canonical combined local-cell snapshot.
- `phase-effects`: immutable version-tagged effect boundary.
- `phase-completions`: replayable impure-completion admission.

`qbl-reference` should remain test-only. `qbl-persistence` should be retained as a legacy primitive/local-Orthad codec and verification fixture, not the preferred production persistence path.

## Composition modules

Keep these as explicit reusable transaction layers:

- `phase-world`: one local Phase/world transaction.
- `phase-causal`: two-cell coordination.
- `phase-region`: bounded active-frontier coordination.

## CP-era scenario modules

The following modules increasingly repeat ownership, residency, handoff, snapshot, retry, and replay mechanics:

- `phase-slice`
- `phase-traversal`
- `phase-return`
- `phase-route`
- `phase-graph`
- `phase-multigraph`

Recommended destination: one `phase-worldgraph` crate with internal modules for residency, topology, traveler occupancy, claim arbitration, and handoff publication. Keep the CP crates as compatibility facades until equivalence tests pass.

## CLI consolidation

Fifteen CLI crates are useful as checkpoint evidence but are not an efficient product surface. Replace them with one `qbl-engine-cli` binary using subcommands. Preserve current outputs as golden integration tests.

## Refactor order

1. Tag and checksum the accepted CP20 tree.
2. Add cross-language scenario fixtures before moving code.
3. Introduce shared internal worldgraph types without changing public behavior.
4. Move route, graph, and multigraph logic behind compatibility facades.
5. Consolidate CLIs.
6. Remove duplicate implementation only after native and Rust replay fingerprints match all accepted fixtures.

## Constraint

Do not genericize the assembly kernel or permit coordinators to select, queue, or reinterpret B/Q/L. Consolidation is structural, not semantic.
