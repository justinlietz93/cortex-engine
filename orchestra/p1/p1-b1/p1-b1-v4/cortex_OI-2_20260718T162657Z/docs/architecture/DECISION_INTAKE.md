# Fable 5 decision intake

Fable's documents are valuable engineering input. They are not architecture
decisions merely because they are stored in the repository.

| Input | Classification | Active decision |
|---|---|---|
| Long-run selector and L-gap observations | Reproducible evidence to rerun | Used as validation context, not a new law |
| Proposed `orthad-core` sequence | Engineering proposal | Core ownership and OI ordering adopted by ADR-0002 and ADR-0009 |
| Tier 0/1/2 persistence | Optimization and operations proposal | Deferred by ADR-0010 |
| Zero-byte relation/chart/transfer storage | Representation proposal | Deferred by ADR-0011 |
| Bit-window selector fast path | Optimization proposal | Deferred by ADR-0012 |
| Fixed world-query whitelist | Integration-policy proposal | Deferred by ADR-0013 |
| Suggested 300 ns mean tick budget | Performance hypothesis | Measure during OI-6; not an acceptance threshold |
| In-repository minimal big integer | Dependency proposal | Resolved by ADR-0015: private exact crate with CP11 provisioning semantics; proposal details are not adopted by copy |
| Lean toolchain execution | Validation task | Track as evidence, not a claim that the mathematics is incomplete |

The source documents remain unchanged under
`docs/research-inputs/fable-observations/`.
