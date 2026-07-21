![Cortex Banner](assets/cortex-banner.png)

# Cortex

This repository is at the post-CP20 Orthad integration boundary. CP0 through
CP20 remains the tested executable substrate. The completed lifted object and
Orthad recurrence are the mathematical starting point for all new engine work.

The retained object is:

$$
\widehat{\Xi}_t =
\left(
\Xi_t,
P_t,
\Omega_t^+,
\Omega_t^-,
T_t^{+\to-},
T_t^{-\to+}
\right).
$$

It includes primitive custody, the primary relation hierarchy, both opposed
charts, and both directed transfers. These components are complete and ready
for implementation. They are not reconstructed from the older local-axis
kernel as a source of mathematical authority.

## Documentation authority

| Location | Role | Decision authority |
|---|---|---|
| [`docs/architecture/`](docs/architecture/) | Active Cortex and lifted-object ADRs | Implementation decisions, subordinate to the rule lock |
| [`docs/research-inputs/orthad-rule-lock-v1.3/`](docs/research-inputs/orthad-rule-lock-v1.3/) | Current user-ratified Orthad rule lock and propagated control set | Highest retained mathematical authority |
| [`docs/research-inputs/orthad-implementation-handoff/`](docs/research-inputs/orthad-implementation-handoff/) | Accepted implementation contract, derivations, exact reference code, and oracles | Mathematical implementation source |
| [`docs/research-inputs/fable-observations/`](docs/research-inputs/fable-observations/) | Engineering observations and proposals | No, unless adopted by an ADR |
| [`qbl-engine-cp20/`](qbl-engine-cp20/) | Tested CP0 through CP20 executable substrate | Behavioral baseline, not current Orthad mathematics |
| [`offline-dev-validation/`](offline-dev-validation/) | Offline-only independent validation utilities and target evidence | No engine dependency, runtime role, or recurrence authority |
| [`docs/historical-canon/`](docs/historical-canon/) | Superseded ADRs, packets, and retrospective evidence | No current authority |
| [`orchestra/`](orchestra/) | Immutable workflow and handoff provenance | No current authority |

If sources conflict, follow
[`ADR-0001`](docs/architecture/ADR-0001-canonical-source-authority.md).
There is one active architecture tree: `docs/architecture/`.

## Integration invariants

1. `Xi_t` self-emits exactly one `B`, `Q`, or `L`, with `B > Q > L` priority.
   No caller, runner, scheduler, or API argument supplies a primitive.
2. Every next-state component is computed from one immutable pre-tick lifted
   state and that same self-emitted operator. For `B`, the refinement factor
   comes from `q_t`, never `q_(t+1)`.
3. Custody, the relation hierarchy, both charts, both transfers, the exact
   word, version, fingerprint, and receipt publish atomically or not at all.
4. Lazy or compressed storage is valid only when every point, relation, chart
   image, and transfer image remains exactly reconstructible.
5. Persistence and memory residency do not confer simulation authority.
6. Cortex consumes versioned exact Orthad results. A gameplay scheduler cannot
   choose primitives or mutate Orthad.
7. Pausing and host cadence change only the number of committed ticks. They
   never enter recurrence or alter an executed operator prefix.
8. World admission is a separate, versioned mapping from committed Orthad
   observations to typed world operations.

## Path forward

The active ADR sequence and checkpoint gates are indexed in
[`docs/architecture/README.md`](docs/architecture/README.md). Work proceeds as
lifted core state, exact views, persistence, Cortex port, world admission, and
deep validation. This sequence is named `OI`, not `CP21`; it does not rewrite
the CP0 through CP20 record.

The OI-1 core, OI-2 exact lifted views, OI-3 exact persistence, OI-4 read-only
Cortex port, OI-5 world-admission mechanism, and OI-6 release-validation layer are implemented in
[`orthad-engine/`](orthad-engine/). It is a separate Rust workspace containing
the arbitrary-width exact arithmetic, six-component lifted-state core, and
typed, version-bound read-only query surface. It also contains the exact
`OrthadSnapshotV1`, append-only CP12 extension boundary, and independent
residency container. The Cortex port depends only on an execution-free exact
read contract and cannot reach the Orthad runner or persistence surface. The
admission crate depends only on that read port, stages complete world
candidates before publication, and ships with an empty production policy
registry until a concrete domain mapping is separately ratified.
Current validation is recorded in
[`docs/OI1_IMPLEMENTATION_REPORT_20260718.md`](docs/OI1_IMPLEMENTATION_REPORT_20260718.md),
[`docs/OI2_IMPLEMENTATION_REPORT_20260718.md`](docs/OI2_IMPLEMENTATION_REPORT_20260718.md),
[`docs/OI3_IMPLEMENTATION_REPORT_20260718.md`](docs/OI3_IMPLEMENTATION_REPORT_20260718.md),
[`docs/OI4_IMPLEMENTATION_REPORT_20260718.md`](docs/OI4_IMPLEMENTATION_REPORT_20260718.md),
and [`docs/OI5_IMPLEMENTATION_REPORT_20260718.md`](docs/OI5_IMPLEMENTATION_REPORT_20260718.md).
OI-6 evidence is recorded in
[`docs/OI6_IMPLEMENTATION_REPORT_20260718.md`](docs/OI6_IMPLEMENTATION_REPORT_20260718.md),
[`docs/OI6_DEEP_ORACLE_REPORT_20260718.md`](docs/OI6_DEEP_ORACLE_REPORT_20260718.md),
and
[`docs/OI6_PERFORMANCE_CHARACTERIZATION_20260718.md`](docs/OI6_PERFORMANCE_CHARACTERIZATION_20260718.md).
The billion-tick compact validator remains outside the engine under
[`offline-dev-validation/`](offline-dev-validation/); it is release evidence,
not runtime authority.

## CP0 through CP20 regression baseline

```bash
cd qbl-engine-cp20
make check
cargo test --workspace
```

The complete historical checkpoint narrative is retained under
[`docs/historical-canon/cp0-cp20/`](docs/historical-canon/cp0-cp20/).

## OI-7 first-L geometry/QGT research probe

OI-7 adds a nonproduction measurement package at
[`research/first-l-qgt-probe/`](research/first-l-qgt-probe/). It measures the
first `L` transition directly in the implemented relation field, tests the
pre-L/post-L projective change in `Q`, computes an exact first-L QGT candidate,
and searches the cross-layer residual for coherent and localized modes. It
adds no world mapping, renderer, primitive input, or external clock. Results
are recorded in
[`docs/OI7_FIRST_L_QGT_EXPERIMENT_REPORT_20260719.md`](docs/OI7_FIRST_L_QGT_EXPERIMENT_REPORT_20260719.md).
