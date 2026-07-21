# Acceptance matrix

| Requirement | CP0–CP6.1 | CP7 | CP8 | CP9 | CP10 | CP11 | CP12 | CP13 | CP14 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Zero third-party Rust dependencies | PASS | PASS | PASS | PASS | PASS | PASS | PASS by manifests | PASS by manifests | PASS by manifests |
| Assembly has no undefined symbols or syscalls | PASS | retained | retained | retained | retained | PASS wide | retained | retained | retained |
| Autonomous `B > Q > L` | PASS | unchanged | retained | retained per participant | retained per participant | PASS wide | retained | unchanged | unchanged |
| Permanent primitive word required | NO | NO | NO | NO | NO | NO | NO | NO | NO |
| Primitive discarded after atomic mutation | PASS | unchanged | PASS | receipt only | receipt only | PASS | retained | unchanged | unchanged |
| Recovered local-Orthad mutation | PASS | unchanged | coupled | retained per cell | retained per cell | widened | persisted | observed only | no authority |
| Wordless Phase persistence | PASS local | retained | retained | retained | retained | wide state available | combined cell | unchanged | unchanged |
| Fixed-capacity local world state | N/A | PASS | retained | retained | retained | retained | persisted | observed only | no authority |
| Stable key and generational identity | N/A | PASS | retained | retained | retained | retained | persisted | source tagged | request/content tagged |
| No-work leaves state unchanged | N/A | PASS | PASS local | PASS pair | PASS frontier | PASS wide | retained | PASS pipeline | PASS stream |
| Joint Phase/world commit and rollback | N/A | N/A | PASS | composed | frontier-wide | provisioning-safe | persisted together | untouched | untouched |
| Independent local progression | N/A | N/A | PASS | retained | retained | retained | independently streamable | version tagged | independent streams |
| Version-guarded cross-cell coordination | N/A | N/A | N/A | PASS | PASS all participants | retained | local receipt only | effect source tag | inherited source tag |
| No global tick or external primitive dispatcher | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |
| Wide pair/product arithmetic | NO | NO | NO | NO | NO | PASS | persisted | unchanged | unchanged |
| Combined local-cell crash persistence | NO | NO | NO | NO | NO | NO | PASS | unchanged | unchanged |
| Full dual-chart Orthad recurrence | outside checkpoint scope | outside checkpoint scope | outside checkpoint scope | outside checkpoint scope | outside checkpoint scope | outside checkpoint scope | outside checkpoint scope | outside checkpoint scope | outside checkpoint scope |
| Version-tagged render/audio/stream effects | N/A | N/A | N/A | N/A | N/A | N/A | N/A | PASS | consumed as request custody |
| Stale presentation discard without simulation mutation | N/A | N/A | N/A | N/A | N/A | N/A | N/A | PASS | retained |
| Deterministic impure completion replay | N/A | N/A | N/A | N/A | N/A | N/A | N/A | N/A | PASS |
| Raw pointer/OS handle/completion time retained | N/A | N/A | N/A | N/A | N/A | N/A | N/A | N/A | NO |

Current status overlay: the full lifted object and complete Orthad recurrence are **READY FOR INTEGRATION**. The row above preserves historical CP0–CP14 implementation scope and must not be read as current mathematical status.

## CP15 acceptance

| Claim | Native | Rust source | Audit | Result |
|---|---:|---:|---:|---|
| bootstrap commits Phase and actor spawn atomically | yes | yes | yes | PASS |
| stream request retains exact committed source version | yes | yes | yes | PASS |
| completion admission does not mutate simulation | yes | yes | yes | PASS |
| stale completion rejects before local mutation | yes | yes | yes | PASS |
| activation fault rolls back Phase and world | yes | yes | yes | PASS |
| duplicate activation is exactly-once | yes | yes | yes | PASS |
| no global tick or external primitive dispatch | yes | yes | yes | PASS |

## CP16 acceptance

| Claim | Native | Rust source | Audit | Result |
|---|---:|---:|---:|---|
| destination completion is observational | yes | yes | yes | PASS |
| source remains active while destination loads | yes | yes | yes | PASS |
| two-cell handoff is atomic | yes | yes | yes | PASS |
| traveler health and stable identity survive | yes | yes | yes | PASS |
| provisioning fault preserves retry | yes | yes | yes | PASS |
| no global tick or primitive dispatch | yes | yes | yes | PASS |

## CP17 acceptance

| Claim | Native | Rust source | Audit | Result |
|---|---:|---:|---:|---|
| empty origin snapshot and eviction do not advance simulation | yes | yes | yes | PASS |
| active zone continues while origin is nonresident | yes | yes | yes | PASS |
| restore reproduces exact retained origin state | yes | yes | yes | PASS |
| corrupt snapshot rejection is atomic | yes | yes | yes | PASS |
| explicit return publishes both cells or neither | yes | yes | yes | PASS |
| each return participant selects its own QBL primitive | yes | yes | yes | PASS |
| provisioning retry and duplicate idempotence | yes | yes | yes | PASS |
| permanent primitive word or global tick introduced | no | no | yes | PASS |

## CP18 acceptance

| Claim | Native | Rust source | Audit | Result |
|---|---:|---:|---:|---|
| bounded route retains independent zone cells | yes | yes | yes | PASS |
| empty nonactive members evict and restore exactly | yes | yes | yes | PASS |
| active member advances while other members are nonresident | yes | yes | yes | PASS |
| adjacent handoff is guarded by both local commit IDs | yes | yes | yes | PASS |
| source and destination select QBL independently | yes | yes | yes | PASS |
| pair handoff publishes both Phase/world cells or neither | yes | yes | yes | PASS |
| stale, corrupt, and provisioning failures are atomic | yes | yes | yes | PASS |
| nonparticipants remain unchanged | yes | yes | yes | PASS |
| global tick or external primitive dispatch introduced | no | no | yes | PASS |


## CP19 acceptance

| Claim | Native | Rust source | Audit | Result |
|---|---:|---:|---:|---|
| bounded connected adjacency graph custody | yes | yes | yes | PASS |
| edge order/orientation canonicalizes to stable scoped keys | yes | yes | yes | PASS |
| branch destination requires an admitted edge | yes | yes | yes | PASS |
| source and destination select QBL independently | yes | yes | yes | PASS |
| edge-local handoff publishes both cells or neither | yes | yes | yes | PASS |
| inactive branches may be independently nonresident | yes | yes | yes | PASS |
| stale, nonedge, corrupt, and provisioning failures are atomic | yes | yes | yes | PASS |
| nonparticipants remain unchanged | yes | yes | yes | PASS |
| graph tick or external primitive dispatch introduced | no | no | yes | PASS |

## CP20 acceptance

| Claim | Native | Rust source | Audit | Result |
|---|---:|---:|---:|---|
| multiple stable traveler identities share one retained graph | yes | yes | yes | PASS |
| node occupancy and pending node/edge ownership are explicit | yes | yes | yes | PASS |
| same-edge conflicts resolve by canonical stable traveler order | yes | yes | yes | PASS |
| overlapping-node conflicts reject deterministically | yes | yes | yes | PASS |
| claim admission has no Phase/world mutation authority | yes | yes | yes | PASS |
| every granted handoff publishes only its source/destination pair | yes | yes | yes | PASS |
| disjoint claim publication order converges | yes | yes | yes | PASS |
| provisioning failure preserves the exact claim for retry | yes | yes | yes | PASS |
| empty-node snapshots, duplicate idempotence, and replay remain valid | yes | yes | yes | PASS |
| graph-wide scheduler, tick, or primitive dispatch introduced | no | no | yes | PASS |
