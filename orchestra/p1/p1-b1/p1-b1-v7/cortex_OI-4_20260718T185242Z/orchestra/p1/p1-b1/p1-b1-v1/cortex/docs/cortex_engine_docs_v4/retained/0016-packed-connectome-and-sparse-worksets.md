# ADR 0016: Packed Connectome State and Sparse Worksets

## Status
Proposed

## Context

The current native connectome demonstrates the intended sparse dynamic behavior, but its representation is not yet appropriate for the highest-performance engine path. It uses:

- `Vec<Vec<Edge>>` adjacency;
- duplicated undirected edge state;
- `phi_curr`, `phi_prev`, and `phi_dot` arrays;
- ordered sets and temporary vectors during `step`;
- full-array cloning and scans in paths that are semantically sparse.

These choices are valid for a reference implementation. They create unnecessary allocation, pointer chasing, duplicated state, and memory traffic in the production path.

## Decision

Retain the current implementation as a semantic reference and build an optimized connectome representation with:

- one canonical record per undirected edge;
- contiguous struct-of-arrays node and edge fields;
- adjacency as compact edge-ID references;
- `value + velocity` state where algebraically equivalent to current/previous storage;
- epoch-marked sparse worksets;
- preallocated event, walker, and bond-proposal buffers;
- staged topology edits with bounded capacity;
- zero general heap allocation during steady-state `step`.

Do not change the accepted numeric model in the same milestone as the storage rewrite. Representation equivalence must be established before `f32`, fixed-point, SIMD, transcendental approximation, or parallelization changes are accepted.

## Invariants

- Every undirected bond has one authoritative dynamic state.
- Adjacency references never duplicate mutable bond values.
- Topology edits become visible only at the defined commit boundary.
- Sparse worksets have deterministic membership and iteration order.
- Capacity exhaustion is explicit and deterministic.
- The optimized implementation can emit the same semantic trace as the reference under the accepted numeric contract.
- No optimization changes Xi phase eligibility or observation/influence schema.

## Detailed design

### Canonical storage

```text
Node fields
  phi[]
  phi_velocity[]
  debt[]
  last_visit[]
  adjacency_start[]
  adjacency_count[]

Edge fields
  endpoint_a[]
  endpoint_b[]
  psi[]
  psi_velocity[]
  geometric_weight[]
  flags[]

Adjacency references
  edge_id[]
```

Dynamic edges may use a bounded overlay pool until compaction. The base adjacency remains packed and immutable during evaluation.

### Algebraic state reduction

For the current node update:

\[
\phi_{new} = \frac{rhs + (2\tau + 1)\phi - \tau\phi_{prev}}{\tau + 1}
\]

let:

\[
v = \phi - \phi_{prev}.
\]

Then:

\[
\phi_{new} = \phi + \frac{rhs + \tau v}{\tau + 1}.
\]

After the update:

\[
v_{new} = \phi_{new} - \phi.
\]

The same transformation is available for bond state when its recurrence has the same current/previous form. This can remove one full node array, duplicated derivative recomputation, and the full clone used only to recover the prior current value.

This identity must be verified against the exact source recurrence before implementation. Any source term that reads `phi_prev` independently would invalidate the reduction.

Formal companions are provided in `verification/ConnectomeStateReduction.lean` and `verification/connectome_state_reduction.ipynb`. The supplied source uses `phi_prev` only in initialization, common-well contraction, this recurrence, state rollover, and the C inspection API; the optimized API can reconstruct previous state as `phi - velocity`.

### Sparse worksets

Use epoch-marked membership:

```rust
pub struct SparseSet {
    marks: Vec<u32>,
    epoch: u32,
    items: Vec<u32>,
}
```

Insertion is constant-time and allocation-free after capacity reservation. Canonical iteration is achieved by canonical production order or a bounded deterministic radix/order pass over active IDs.

Named worksets include:

- stimulated;
- observed;
- unsettled;
- active;
- warm;
- topology proposals;
- nonzero velocity.

### Cached quantities

Quantities depending only on stable topology or slowly changing edge weights are cached and invalidated explicitly. Repeated divisions, edge-weight sums, and transcendental functions are profiled after the storage rewrite.

## Consequences

### Benefits

- Lower memory footprint and better cache locality.
- No mirrored mutable edge-state divergence.
- Sparse cost scales with active nodes and edges rather than total capacity.
- Hot loops become easier to vectorize or parallelize later.
- Zero-allocation stepping becomes achievable.

### Costs and risks

- Dynamic topology management becomes more explicit.
- Packed compaction and free-list design require care.
- The reference and optimized implementations must coexist during validation.
- Numeric equivalence may expose existing order dependence that was hidden by container traversal.

## Alternatives considered

### Keep `Vec<Vec<Edge>>` permanently

Rejected for the highest-performance path because it duplicates edge state and fragments memory.

### Convert to fixed-point during the same rewrite

Rejected because representation and arithmetic changes would be difficult to isolate when traces diverge.

### Use dense adjacency matrices

Rejected because memory and full-scan cost scale quadratically and violate sparse intent.

### Hand-write the connectome in assembly first

Rejected because the dominant current costs are representation, allocation, cloning, and memory traffic.

## Verification gate

- Reference and packed implementations consume the same observation trace.
- Node, edge, walker, debt, bond, and influence traces match under the selected numeric tolerance or bitwise contract.
- Algebraic state reduction passes symbolic identity and randomized recurrence tests.
- Steady-state `step` performs zero general heap allocations after warm-up.
- Peak causal state and scratch stay within ADR 0012 budgets.
- Active-set fixtures show work proportional to active state rather than total capacity.

## Revisit triggers

- Profiling shows dynamic topology churn makes packed compaction dominant.
- The accepted recurrence uses previous state independently and prevents the proposed state reduction.
- A different sparse graph representation demonstrates lower total complexity and equal or better measured performance.
