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
| [`docs/historical-canon/`](docs/historical-canon/) | Superseded ADRs, packets, and retrospective evidence | No current authority |
| [`orchestra/`](orchestra/) | Immutable workflow and handoff provenance | No current authority |

If sources conflict, follow
[`ADR-0001`](docs/architecture/ADR-0001-canonical-source-authority.md).
There is one active architecture tree: `docs/architecture/`.

## Integration invariants

1. `Xi` selects exactly one `B`, `Q`, or `L` internally, with `B > Q > L`
   priority. No Cortex caller supplies a primitive.
2. One primitive tick updates custody, the relation hierarchy, both charts, and
   both transfers as one atomic lifted-state transition.
3. Lazy or compressed storage is valid only when every point, relation, chart
   image, and transfer image remains exactly reconstructible.
4. Persistence and memory residency do not confer simulation authority.
5. Cortex consumes versioned exact Orthad results. A gameplay scheduler cannot
   choose primitives or mutate Orthad.
6. World admission is a separate, versioned mapping from committed Orthad
   observations to typed world operations.

## Path forward

The active ADR sequence and checkpoint gates are indexed in
[`docs/architecture/README.md`](docs/architecture/README.md). Work proceeds as
lifted core state, exact views, persistence, Cortex port, world admission, and
deep validation. This sequence is named `OI`, not `CP21`; it does not rewrite
the CP0 through CP20 record.

## CP0 through CP20 regression baseline

```bash
cd qbl-engine-cp20
make check
cargo test --workspace
```

The complete historical checkpoint narrative is retained under
[`docs/historical-canon/cp0-cp20/`](docs/historical-canon/cp0-cp20/).
