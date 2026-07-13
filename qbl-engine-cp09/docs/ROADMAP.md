# Iterative executable roadmap

## Closed

### CP0: ABI proof
Rust/C/assembly-compatible layouts and direct assembly linkage.

### CP1: balanced refinement
Exact `B(u,v)=(v,u+v)` with checked fixed-width failure.

### CP2: primitive admission
Non-mutating `N(A)`, `j`, capacity, and unique `B > Q > L` inspection.

### CP3: atomic custody transition
Exactly one assembly-owned primitive mutation plus disposable receipt.

### CP4: packed trace oracle
Exact finite-prefix recording for differential verification only.

### CP5: transient primitive / retained local Orthad
The letter mutates the recovered active-axis state and is discarded.

### CP6: canonical retained-state persistence
Wordless snapshot, corruption rejection, atomic replacement, and continuation.

### CP6.1: semantic storage correction
Unused axis capacity is allocation slack, not authoritative Orthad state.

### CP7: admitted-cause one-zone world core
Fixed SoA storage, stable keys, typed intents, deterministic reducers, and
atomic commit.

### CP8: local-causal Phase/world transaction
One admitted local work boundary stages one autonomous QBL/Orthad mutation and
one local world transition. Both commit or neither commits.

### CP9: hierarchical causal pair coordination
Two cells participate in one version-guarded transaction. Each cell retains
local QBL autonomy. Canonical zone ordering and staged publication produce one
scoped receipt without a global simulation tick.

## Next

### CP10: fixed-width exhaustion and wide retained storage
- multi-limb pair and product representation;
- deterministic caller provisioning;
- no assembly allocation;
- retry without duplicated Phase, world, or cross-cell mutation;
- retained-axis growth beyond the current u64 corridor;
- preserve CP8 and CP9 atomicity across provisioning failure.

### CP11: combined local-cell persistence
- versioned snapshot containing Phase state and local world state;
- destroy/load/continue equivalence;
- independently streamable cells;
- scoped coordinator receipts without a world-wide save barrier.

### CP12: narrow playable 3D world-data slice
A small streamed-zone workflow using only versioned causes and intents, with
rendering observational and version-tagged.

### CP13: N-participant causal graph
Generalize CP9 only after pair semantics and wide-state failure paths remain
stable.

### Future: complete dual-chart Orthad integration
Begins only after the exact pairing, opposed-chart, and directed-transfer
recurrences are recovered or derived.
