# 04 — Decision Log

## Accepted decisions

| ID | Decision | Why | Evidence class |
|---|---|---|---|
| D-001 | Assembly owns primitive admission and one-step QBL custody mutation. Rust/native layers orchestrate memory, world state, persistence, testing, and diagnostics. | Keeps the primitive kernel specialized, minimal, and independently auditable. | CURRENT-CANON RESULT |
| D-002 | `X_t` alone self-selects one primitive under `B > Q > L`. | Prevents an Orthad, coordinator, scheduler, or external word from driving the engine. | RULE |
| D-003 | The primitive receipt is transient in production. | The retained state records its consequences; a permanent word is unnecessary for world execution. | CURRENT-CANON RESULT |
| D-004 | CP4 packed history remains a finite verification oracle, not production authority. | Preserves differential traceability without infinite word storage. | CURRENT-CANON RESULT |
| D-005 | Production persistence is wordless and semantic. Spare allocation capacity is not state. | CP6.1 corrected equality and serialization around actual axis count. | CURRENT-CANON RESULT |
| D-006 | World work advances locally from admitted causes. | Avoids a universal cadence and makes work proportional to the active frontier. | CURRENT-CANON RESULT |
| D-007 | Global history is a causal partial order, not a global simulation tick. | Pair and region transactions need only local version and parent dependencies. | CURRENT-CANON RESULT |
| D-008 | Presentation effects and impure completions are version-tagged records without direct simulation authority. | Prevents I/O timing from mutating authoritative world state. | CURRENT-CANON RESULT |
| D-009 | Traversal, return, route, graph, and occupancy publication are explicit, version-guarded, and pair-local. | Preserves local QBL autonomy and failure atomicity. | CURRENT-CANON RESULT |
| D-010 | Fixed-width exhaustion requests caller provisioning and retries the same cause exactly once. | Assembly remains allocation-free and authoritative state remains unchanged on demand. | CURRENT-CANON RESULT |
| D-011 | CP20 is the stop boundary for the documented executable roadmap. | The accepted ADR/roadmap set contains no evidence-backed CP21. | CURRENT-CANON RESULT |
| D-012 | Preserve CP0–CP20 as immutable provenance; consolidate only on a new branch behind equivalence tests. | Prevents refactoring from erasing the validated developmental record. | CURRENT-CANON RESULT |
| D-013 | The full lifted object and complete Orthad recurrence are complete and ready for integration. | Direct user ratification supersedes pre-closure project-status wording while preserving the exact semantic rules. | CURRENT-CANON RESULT |

## Rejected or quarantined paths

| ID | Rejected path | Reason for rejection | Evidence class |
|---|---|---|---|
| R-001 | Treat Orthad as selector, controller, veto, or scheduler. | Directly violates primitive autonomy. | RULE |
| R-002 | Fixed `R/S/T`, 64-step, clocked, or externally supplied production schedule. | Replaces current-state primitive selection and was explicitly excluded by the active custody law. | RULE |
| R-003 | Split primitives by chart, such as `B+` and `B-`, or apply inverse primitive to the second chart. | Counter-orientation belongs to retained chart state, not to different primitive choices. | RULE |
| R-004 | Map `B`, `Q`, or `L` directly to movement, rotation, spawn, terrain, rendering, or other gameplay semantics. | QBL is the retained causal kernel, not a game command alphabet. | CURRENT-CANON RESULT |
| R-005 | Let asset completion directly activate or mutate simulation. | Completion is an admitted observational record; explicit gameplay cause is required. | CURRENT-CANON RESULT |
| R-006 | Use a global graph scheduler to resolve all movement. | CP20 uses canonical claim arbitration and pair-local publication, not graph-wide time. | CURRENT-CANON RESULT |
| R-007 | Store the infinite primitive word as production history. | Retained semantic state and snapshots already carry the required consequences. | CURRENT-CANON RESULT |
| R-008 | Replace or “repair” the completed Orthad carrier, matrices, transfers, or `L` values with candidate formulas, known constructions, search, or fitting. | ORTHAD-013 forbids externally supplied retained structure; integration must use the exact accepted artifact. | RULE |
| R-009 | Invent CP21 after CP20. | The roadmap explicitly ends at review. | CURRENT-CANON RESULT |
| R-010 | Replace the validated artifact with a shallow approximation or “simulation” when actual code is available. | The user's repeated intent is to run and evolve the actual implementation. | RECOVERED |

## Open owner decisions

| ID | Decision needed | Default until answered | Evidence class |
|---|---|---|---|
| O-001 | Exact Orthad integration first or productization/hardening first? | Preserve CP0–CP20 and prepare a versioned integration branch. | PROVISIONAL |
| O-002 | Is x86-64 Linux the declared v0 platform? | Do not promise portability or a broad ABI freeze. | PROVISIONAL |
| O-003 | Freeze snapshot v1 only, primitive ABI plus snapshot v1, or nothing public yet? | Preserve v1 decoder behavior internally without a public compatibility announcement. | PROVISIONAL |
| O-004 | Keep checkpoint crates as public facades after consolidation? | Keep facades until equivalence evidence exists. | PROVISIONAL |
