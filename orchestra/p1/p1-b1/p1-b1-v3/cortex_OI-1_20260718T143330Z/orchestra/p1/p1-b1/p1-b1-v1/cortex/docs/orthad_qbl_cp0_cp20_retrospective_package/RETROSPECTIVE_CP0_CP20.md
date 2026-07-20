# Orthad/QBL Engine CP0-CP20 Architectural Retrospective

**Review date:** 2026-07-13  
**Review boundary:** CP20 target acceptance  
**Primary evidence:** accepted CP20 archive, checkpoint ADRs and reports, Acer target validation logs, benchmark outputs, manifests, source tree, and static audits.

## Executive verdict

The documented executable roadmap is complete. CP20 is the correct implementation stop condition.

The stack now proves a coherent chain from assembly-owned autonomous QBL custody through local Phase/world transactions, wide retained state, wordless persistence, version-tagged effects, deterministic completion admission, streamed zone activation, cross-zone traversal, eviction and restoration, retained routes, branching graphs, and bounded multi-traveler occupancy.

The strongest result is not feature count. It is that the same authority boundary survived every layer:

```text
admitted cause
  -> local X_t autonomously selects B > Q > L
  -> retained Phase/Orthad and world state stage together
  -> exact versions validate
  -> all required participants publish or none publish
  -> effects and completions remain observational until a later explicit cause
```

No global simulation tick, external primitive dispatcher, permanent production word, I/O mutation authority, or world-wide save barrier was introduced.

The implementation is a strong deterministic world-data and causal-transaction foundation. It is not a complete general-purpose 3D game engine, a portable public ABI, or a concurrency-proven runtime. CP0–CP20 is also a pre-integration Orthad baseline: the full lifted object and complete Orthad recurrence are now accepted current-canon results and are **READY FOR INTEGRATION** through an exact, versioned revision.

## Key conclusions

| Area | Verdict | Meaning |
|---|---|---|
| Semantic fidelity | Strong | The QBL authority and Orthad boundary remained intact through CP20. |
| Deterministic correctness | Strong | Rollback, stale-version rejection, idempotence, replay, and corruption controls are extensive. |
| Persistence | Strong | Combined local-cell snapshot v1 is the most freeze-ready durable artifact. |
| Architecture | Coherent but ready to consolidate | CP-era route/graph modules increasingly repeat the same custody machinery. |
| ABI readiness | Partial | Primitive semantics and snapshot v1 can be stabilized; most v0 in-memory structs should remain internal. |
| Test evidence | Strong locally, incomplete operationally | Threading, portability, randomized long runs, and cross-language higher-layer fixtures remain open. |
| Performance | Healthy directional profile | Primitive costs remained stable; orchestration and persistence costs are explicit and understandable. |
| Game readiness | World-data MVP | Input, collision, terrain, renderer integration, animation, networking, and editor systems remain outside the current proof. |
| Full Orthad | Ready for integration | The completed lifted object and Orthad recurrence must be integrated exactly; no engineering proxy is permitted. |

![Capability progression](figures/01_capability_timeline.png)

## 1. Evidence and review method

This review used the complete CP20 source archive rather than only checkpoint summaries. It inspected:

- 18 ADR files and the roadmap;
- 18 Rust library crates and 15 Rust CLI crates;
- native C, x86-64 assembly, headers, snapshots, reports, and audit scripts;
- 20 native checkpoint test programs;
- 102 Rust unit tests;
- 721 native `assert()` calls;
- 16 static audit scripts;
- Acer target benchmark logs from CP5, CP8, and CP10-CP20;
- CP20 target acceptance showing native, sanitizer, Rust, CLI, and benchmark success.

The benchmark plots use measured Acer outputs. Missing checkpoints are not interpolated. Scenario timings are proof-harness costs, not isolated production hot-path costs.

## 2. Progression and stop condition

The roadmap divides naturally into four completed layers.

### CP0-CP6.1: primitive custody and retained local state

This layer established ABI-compatible assembly linkage, exact balanced refinement, autonomous primitive admission, atomic one-step mutation, a verification-only packed word, transient primitive application to recovered local Orthad state, canonical wordless persistence, and the correction that spare axis capacity is not semantic state.

### CP7-CP12: deterministic world transactions and persistence

This layer added fixed-capacity SoA world state, admitted causes, atomic local Phase/world commit, pair and region coordination, wide fixed-limb retained state, provisioning retry, and a combined local-cell snapshot containing both wide Phase/Orthad state and world state.

### CP13-CP17: effects, streaming, traversal, and residency

This layer created immutable version-tagged render/audio/stream effects, deterministic impure-completion admission, a narrow playable streamed-zone slice, atomic cross-zone handoff, and exact eviction/restoration with a separate explicit return cause.

### CP18-CP20: retained world topology and multiple travelers

This layer generalized custody from an ordered route to a branching graph and then to multiple stable traveler identities with explicit node occupancy, node/edge claims, deterministic same-edge conflict resolution, and pair-local publication.

The CP20 target run passed every layer, including same-edge winner selection, disjoint publication commutativity, provisioning retry, corruption rejection, duplicate idempotence, deterministic replay, and all inherited regressions.

There is no documented CP21. The next roadmap entry is the architectural review boundary, followed by a versioned integration track for the completed lifted object and Orthad recurrence.

## 3. Semantic fidelity review

### 3.1 Primitive authority

**Result: PASS.**

Assembly remains the owner of primitive admissibility and exact B/Q/L mutation. Higher layers admit causes and participants but do not queue, assign, or reinterpret primitives. Different participants may lawfully select different primitives in one transaction.

### 3.2 Word custody

**Result: PASS with one intentional legacy surface.**

The production path does not require permanent primitive-word storage. CP4 packed history remains a verification oracle. Wordless snapshots and continuation tests demonstrate that retained state, rather than replayed external syntax, carries production custody.

Recommendation: keep CP4 word recording behind test/debug features and label `qbl-persistence` as legacy verification persistence. The CP12 combined local-cell snapshot should be the preferred production persistence unit.

### 3.3 Orthad scope

**Result: correctly bounded.**

The implementation contains the recovered local active-axis kernel and predates the complete dual-chart overset object. No checkpoint invented primary pairing, opposed-chart matrices, directed transfer, or a primitive-to-gameplay mapping. The later completed artifact is a separate accepted current-canon result.

The code and documentation should retain this permanent status declaration:

> The full lifted object and complete Orthad recurrence are READY FOR INTEGRATION. CP0–CP20 remains the validated pre-integration baseline.

### 3.4 Causality and progression

**Result: PASS.**

Local state advances only under admitted work. Cross-cell work is version-guarded and atomic. Global history is a partial order of local commit IDs and scoped coordination receipts, not a universal cadence.

### 3.5 Presentation and I/O authority

**Result: PASS.**

Effects are immutable observations tagged by source versions. Completion records inherit request identity and source versions. Completion admission alone does not mutate authoritative simulation state. A later explicit gameplay cause is required.

## 4. Architecture review and consolidation

![Architecture map](figures/06_architecture_map.png)

### 4.1 What should remain distinct

The following modules have clear authority boundaries and should remain separate:

- `qbl-abi`
- `qbl-kernel`
- `world-core`
- `phase-wide`
- `phase-cell-persistence`
- `phase-effects`
- `phase-completions`
- `phase-world`
- `phase-causal`
- `phase-region`

`qbl-reference` should remain test-only.

### 4.2 What should consolidate

The progression from `phase-slice` to `phase-multigraph` was valuable because every checkpoint remained executable. It also produced repeated implementations of:

- resident versus snapshotted local cells;
- version guards;
- source/destination staging;
- stable traveler transfer;
- retry after provisioning demand;
- duplicate cause suppression;
- replay fingerprinting.

`phase-route` and `phase-graph` are especially similar. The recommended post-review shape is one `phase-worldgraph` crate with internal modules for topology, residency, traveler occupancy, claim arbitration, and handoff publication. Existing checkpoint crates should remain compatibility facades until equivalence fixtures pass.

### 4.3 CLI surface

Fifteen CLI crates are excellent checkpoint evidence but excessive as a product interface. Consolidate them into one `qbl-engine-cli` with stable subcommands. Preserve current stdout as golden integration fixtures.

### 4.4 Provenance rule

Do not rewrite the accepted CP0-CP20 archive. Tag and checksum it as the immutable provenance baseline. Consolidation belongs on a new branch and must prove equivalent retained-state fingerprints before deleting duplicated code.

Detailed plan: `review/CONSOLIDATION_PLAN.md`.

## 5. ABI and snapshot freeze review

### 5.1 Freeze-ready

The strongest compatibility candidate is `phase_cell_snapshot_v1`.

It has an explicit version, canonical little-endian representation, native/Rust byte agreement, exhaustive single-byte corruption checks, truncation checks, semantic validation independent of checksum, destination failure atomicity, and destroy/load/continue equivalence.

Recommendation: freeze v1 decoder compatibility and canonical bytes. Future changes should write v2 while preserving v1 reads.

### 5.2 Semantics that can be ratified

The primitive semantic contract can be ratified now:

- autonomous `B > Q > L` priority;
- exactly one primitive per admitted step;
- no mutation on failure;
- primitive receipt is disposable;
- no external primitive scheduler.

### 5.3 Not freeze-ready

Do not freeze every v0 C struct. Effects, completions, route, graph, claim, and some world structures are in-memory fixed-capacity implementation types. They lack one uniform version-negotiation and layout-evolution policy and are likely to change during consolidation.

The constant name `QBL_ABI_VERSION_V0` with encoded value `0x00010004` should be resolved before a public ABI declaration. Perform a dedicated symbol, calling-convention, enum-extension, reserved-field, endian, and platform-layout review.

Detailed recommendation: `review/ABI_SNAPSHOT_FREEZE.md`.

## 6. ADR review

### Finding

- ADR-0033 is duplicated.
- ADR-0034 is absent.
- CP16 streamed cross-zone handoff has no dedicated ADR.
- Several ADRs omit status or use inconsistent status wording.

### Proposed normalization

Keep regional active frontier as ADR-0033, rename caller-provisioned wide Phase state to ADR-0034, add CP16 as ADR-0039, and shift the later CP17-CP20 decisions to ADR-0040 through ADR-0043.

Historical archives should remain untouched. Apply canonical renames only in the post-review branch and keep redirect stubs plus an authoritative `ADR_INDEX.md`.

Detailed mapping: `review/ADR_NORMALIZATION.md`.

## 7. Test adequacy

### 7.1 Existing evidence

The test surface is unusually strong for an iterative research engine:

- exhaustive primitive surfaces;
- differential assembly/reference testing;
- native and Rust codec agreement;
- every-byte corruption and truncation checks;
- semantic corruption with recomputed checksum;
- no-work stability;
- stale-version rejection before mutation;
- rollback under participant and provisioning failure;
- duplicate idempotence;
- deterministic replay;
- GCC optimized, sanitizer, and static-analyzer runs;
- Clang optimized runs;
- target Cargo workspace tests;
- static authority audits.

### 7.2 What the evidence does not prove

The current suite proves deterministic semantics in single-threaded bounded harnesses. It does not yet prove:

- native thread safety or memory ordering;
- absence of data races under parallel publication;
- portable behavior beyond x86-64 Linux;
- long-run randomized worldgraph behavior;
- crash consistency across all persistence/journal boundaries;
- cross-language state equivalence for CP13-CP20 scenarios;
- performance regression limits.

The CP19 clock-skew warnings did not invalidate the passing results, but they expose archive timestamp hygiene that should be corrected in deterministic packaging.

Detailed gaps and priorities: `review/TEST_GAP_REGISTER.md`.

## 8. Performance retrospective

![Kernel latency trend](figures/02_kernel_latency_trend.png)

The primitive path stayed stable as capabilities grew. On the final CP20 Acer run:

- raw assembly B: **1.79 ns**;
- admission inspection: **16.13 ns**;
- mean custody step: **31.64 ns**;
- mean recorded step: **46.86 ns**;
- mean local Orthad step: **87.22 ns**.

This is the correct separation: higher-layer features did not inflate raw primitive execution.

![Latency ladder](figures/03_cp20_latency_ladder.png)

The final transaction costs were:

- local Phase/world commit: **1.23 us**;
- wide local commit: **1.87 us**;
- pair commit: **4.78 us**;
- four-cell frontier commit: **5.16 us**;
- combined cell snapshot encode/decode: **11.33 / 11.38 us**;
- complete multi-traveler conflict plus winning handoff: **17.64 us**;
- complete streamed slice: **18.16 us**;
- complete traversal: **31.34 us**;
- two-handoff route: **37.14 us**;
- two-handoff graph branch: **39.98 us**;
- outbound, eviction, restoration, and return: **44.21 us**.

![Throughput](figures/04_cp20_throughput.png)

The CP20 run sustained approximately:

- 559 million raw B calls/s;
- 62 million inspections/s;
- 12 million Orthad B steps/s;
- 815 thousand local commits/s;
- 209 thousand pair commits/s;
- 194 thousand four-cell frontier commits/s;
- 56.7 thousand conflict-plus-handoff scenarios/s.

Snapshot throughput is approximately 137 MB/s for the 1552-byte combined cell image and 157 MB/s for the 216-byte legacy image, using the measured encode latency.

![Latency amplification](figures/08_latency_amplification.png)

The primary cost center is orchestration, validation, copying, fingerprinting, and persistence, not primitive arithmetic. This is expected and healthy because the cost is visible at explicit authority boundaries.

### Benchmark limitations

The measurements are single target runs, not distributions. Scenario harnesses include different setup and fingerprint costs. Before using them as release gates, add warmup, repeated samples, median and p95, hardware/compiler metadata, and regression thresholds.

Source data and interpretation notes are included under `data/` and `review/BENCHMARK_NOTES.md`.

## 9. Codebase shape

![Codebase composition](figures/05_codebase_composition.png)

The CP20 tree contains approximately:

- 12,978 Rust lines;
- 12,616 C lines;
- 2,317 assembly lines;
- 2,049 header lines;
- 10,447 Markdown lines.

The largest Rust library is `world-core` at about 1,543 lines. The route, graph, and multigraph crates together exceed 2,100 lines, which supports consolidation after behavior is frozen.

No crates.io dependencies are present. This remains aligned with the minimal-dependency requirement.

## 10. Game-engine readiness

### Genuinely usable now

- stable local identities and generational handles;
- deterministic typed world intents;
- local and cross-cell atomic transactions;
- independent cell persistence and streaming;
- replayable completion admission;
- explicit zone activation and traversal;
- retained route and graph custody;
- bounded multi-traveler occupancy and deterministic conflict handling;
- version-tagged presentation commands.

### Still absent

- spatial index and broad/narrow-phase collision;
- terrain and chunk representation;
- input command model;
- animation and skeletal state;
- renderer backend integration;
- audio backend integration;
- gameplay systems such as inventory, combat, quests, vehicles, and AI;
- networking, authority transfer, and reconciliation;
- editor and asset pipeline tooling;
- dynamic capacity strategy beyond current bounded proofs;
- production thread scheduler and worker publication model.

The correct description is therefore **playable world-data slice and causal engine substrate**, not complete 3D game engine.

## 11. Integration boundary

The CP0–CP20 engineering stack should remain frozen as a local active-axis Orthad implementation with explicit mathematical limits.

The completed Orthad integration must carry the accepted:

1. exact primary-pairing recurrence;
2. opposed-chart mutation maps;
3. both directed transfer/reconciliation recurrences;
4. proof that the same primitive mutates the complete retained lifted state as required.

These are completed mathematical inputs to integration, not invitations to rederive or replace them. No selector, heuristic projector, dense hand-admitted block, or gameplay mapping may stand in for the accepted artifact.

## 12. Completed review actions

This retrospective completed the work that did not require owner ratification:

- confirmed the CP20 stop condition;
- audited semantic authority across the full stack;
- identified stable core versus checkpoint-era consolidation candidates;
- produced a proposed ADR renumbering and missing CP16 decision slot;
- produced an ABI and snapshot freeze recommendation;
- quantified source and test inventory;
- registered high-priority evidence gaps;
- parsed Acer benchmark history into reusable CSV data;
- produced eight human-readable figures;
- separated engine-ready infrastructure from missing game systems;
- recorded the historical pre-integration boundary and current integration-ready status for full Orthad.

![Review scorecard](figures/07_review_scorecard.png)

## 13. Decisions requiring owner input

These questions are beyond review because they create new project policy:

1. **Next phase sequencing:** exact Orthad integration first, or engine productization/hardening first?
2. **Platform promise:** declare x86-64 Linux as the v0 target, or require ARM64/other portability before ABI freeze?
3. **Compatibility promise:** freeze snapshot v1 only, primitive ABI plus snapshot v1, or defer all public compatibility guarantees?
4. **Consolidation exposure:** keep checkpoint crates as public compatibility facades, or expose only the consolidated post-review modules?

Until those are answered, the correct state is a completed CP0-CP20 baseline with no invented CP21.

## Appendix A. Deliverable contents

- `RETROSPECTIVE_CP0_CP20.pdf`
- `RETROSPECTIVE_CP0_CP20.docx`
- `RETROSPECTIVE_CP0_CP20.md`
- `figures/01_capability_timeline.png`
- `figures/02_kernel_latency_trend.png`
- `figures/03_cp20_latency_ladder.png`
- `figures/04_cp20_throughput.png`
- `figures/05_codebase_composition.png`
- `figures/06_architecture_map.png`
- `figures/07_review_scorecard.png`
- `figures/08_latency_amplification.png`
- `data/acer_benchmark_trends.csv`
- `data/cp20_latency_ladder.csv`
- `data/cp20_throughput.csv`
- `data/source_file_metrics.csv`
- `data/source_category_summary.csv`
- `data/rust_crate_line_counts.csv`
- `data/adr_inventory.csv`
- `data/test_inventory.csv`
- `review/ADR_NORMALIZATION.md`
- `review/CONSOLIDATION_PLAN.md`
- `review/ABI_SNAPSHOT_FREEZE.md`
- `review/TEST_GAP_REGISTER.md`
- `review/NEXT_ROADMAP_GATE.md`
- `review/BENCHMARK_NOTES.md`

## Appendix B. Source references

Primary repository references:

- `docs/ROADMAP.md`
- `docs/ACCEPTANCE_MATRIX.md`
- `docs/TEST_STRATEGY.md`
- `docs/FRACTAL_QBL_CAUSAL_ARCHITECTURE.md`
- `docs/EMERGENT_LOCAL_PROGRESSION.md`
- `reports/CHECKPOINT_REPORT_CP20.md`
- `include/qbl_abi.h`
- `include/phase_cell_snapshot_v1.h`
- `include/phase_effect_pipeline_v0.h`
- `include/phase_completion_stream_v0.h`
- `crates/*/Cargo.toml`
- CP20 Acer target validation log
