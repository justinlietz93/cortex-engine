# 06 — Next Actions

## Action matrix

| Priority | Action | Owner | Difficulty | Confidence | Completion definition | Evidence class |
|---|---|---|---|---:|---|---|
| P0 | Verify this handoff manifest and both nested package checksums. | Work-mode AI | Low | 100% | `VERIFY.sh` and package-specific checksum commands pass. | CURRENT-CANON RESULT |
| P0 | Read the active rule intake before loading code. | Work-mode AI | Low | 100% | The agent explicitly uses v1.2 and hash `b0a6…bf1d1`. | RULE |
| P0 | Carry the exact completed lifted object and Orthad into a versioned integration branch. | Work-mode AI | High | 95% | The accepted artifact is integrated without proxy formulas, primitive-selection drift, or changes to immutable CP0–CP20 provenance. | CURRENT-CANON RESULT |
| P0 | Choose sequencing: Orthad integration first or productization/hardening first. | User | Low | 100% | One sequence is selected; no mixed implicit roadmap. | PROVISIONAL |
| P1 | Create a post-review branch and tag/checksum the accepted CP20 tree. | Work-mode AI | Low | 98% | Immutable CP20 archive remains byte-identical; new work occurs elsewhere. | CURRENT-CANON RESULT |
| P1 | Normalize ADR identifiers and create `docs/ADR_INDEX.md`. | Work-mode AI | Medium | 95% | Duplicate 0033 repaired, missing CP16 ADR added, aliases retained, historical archives untouched. | PROVISIONAL |
| P1 | Establish snapshot v1 read-compatibility tests using archived fixtures. | Work-mode AI | Medium | 95% | Current and future decoder tests read archived native/Rust fixtures byte-exactly. | CURRENT-CANON RESULT |
| P1 | Build a shared CP13–CP20 cross-language scenario corpus. | Work-mode AI | High | 90% | Native and Rust consume the same causes/completions and produce equal semantic fingerprints. | PROVISIONAL |
| P1 | Add threaded publication and race evidence. | Work-mode AI | High | 85% | Threaded disjoint/overlap tests, memory-order checks, and race detector runs exist. | PROVISIONAL |
| P1 | Add randomized long-run worldgraph replay tests. | Work-mode AI | High | 90% | Seeded multi-traveler, eviction, stale-version, provisioning, and replay sequences converge exactly. | PROVISIONAL |
| P2 | Consolidate route/graph scenario logic into `phase-worldgraph` behind compatibility facades. | Work-mode AI | High | 80% | All accepted CP fixtures and fingerprints remain equal before duplicate code removal. | PROVISIONAL |
| P2 | Consolidate CLIs into one subcommand binary. | Work-mode AI | Medium | 90% | Existing CLI outputs become golden tests; old binaries remain facades for one release cycle. | PROVISIONAL |
| P2 | Decide platform and ABI policy. | User + Work-mode AI | Medium | 85% | x86-64-only or portability-first policy is written; ABI promise matches evidence. | PROVISIONAL |
| P2 | Add renderer/input/collision adapters as consumers of committed state. | Work-mode AI | High | 75% | Adapters cannot select primitives or mutate simulation from presentation completion. | PROVISIONAL |

## Work that is already complete

**Evidence class: CURRENT-CANON RESULT.** No additional checkpoint implementation is required to close the existing roadmap. CP0–CP20, the target validation, and the retrospective are complete.

**Evidence class: CURRENT-CANON RESULT.** This handoff includes the active controls, principal research papers, validated CP20 package, CP20 Acer log, retrospective package, benchmark data, rendered diagrams, claim register, resume prompt, and cryptographic manifest.

## Questions beyond this handoff's authority

1. Should Work mode begin with exact Orthad integration or productization/hardening?
2. Is x86-64 Linux an acceptable declared v0 platform?
3. What compatibility promise should become public?
4. Should checkpoint crates remain supported facades after consolidation?
