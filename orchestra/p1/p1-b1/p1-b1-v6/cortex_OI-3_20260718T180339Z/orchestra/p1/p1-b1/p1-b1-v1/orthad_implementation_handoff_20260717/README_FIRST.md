# Orthad Standalone Engine Implementation Handoff

## Purpose

Build one basic, complete, standalone raw lifted-object engine from the accepted Orthad results.

The engine is not Cortex. It contains no zones, travelers, routes, world cells, streaming, gameplay causes, or other world-engine behavior.

Cortex and `qbl-engine-cp20` are separate engineering references. This handoff supplies the Orthad mathematics and its executable reference models.

## Meaning

The primitive symbols do not traverse a space that already exists. Each internally selected `B`, `Q`, or `L` changes the retained lifted object, extends or reorients the space it has built, and preserves the result for later traversal. The process continues without an intrinsic halt.

The retained state is

\[
\widehat{\Xi}_t=
\left(
\Xi_t,
P_t,
\Omega_t^+,
\Omega_t^-,
T_t^{+\to-},
T_t^{-\to+}
\right).
\]

The Orthad is

\[
\mathcal O(\widehat{\Xi}_t)=
\begin{pmatrix}
\Omega_t^+ & T_t^{-\to+}\\
T_t^{+\to-} & \Omega_t^-
\end{pmatrix}.
\]

## Read in this order

1. `IMPLEMENTATION_CONTRACT.md`
2. `ACCEPTED_RESULTS.md`
3. `VALIDATION_ORACLES.md`
4. `SCOPE_BOUNDARY.md`
5. `AGENT_TASK.txt`
6. The extracted reference code
7. The complete source packages when proof or provenance detail is needed

## Source progression

- v19 establishes the initial relation and first `B` transition.
- corrected v20 establishes the first `Q` transition.
- v21 establishes the first `L`, the hierarchical relation grid, and the immediate post-`L` `B/Q` transitions.
- the generic multilayer model extends the same recurrence to every finite number of completed layers.
- v22 supplies deep QBL, layer-growth, relation-cardinality, and boundary-grammar oracles.

## Deliverable

Produce one standalone implementation that:

- selects `B/Q/L` internally from `Xi`;
- retains the ordered completed-layer hierarchy and one active layer;
- updates the active relation under `B` and `Q`;
- latches and extends under `L`;
- exposes the common primary relation;
- exposes both counter-oriented charts;
- exposes both typed directed transfers;
- preserves old layers exactly;
- snapshots, restores, fingerprints, and continues deterministically;
- matches every accepted finite oracle and the v22 deep QBL/layer checkpoints.

The deliverable is an engine, not another research proposal.
