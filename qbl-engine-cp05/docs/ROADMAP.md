# Iterative executable roadmap

## Closed

### CP0: ABI proof
Rust/C/assembly-compatible layouts and direct assembly linkage.

### CP1: balanced refinement
Exact `B(u,v)=(v,u+v)` with checked fixed-width failure.

### CP2: primitive admission
Non-mutating `N(A)`, `j`, capacity, and unique `B > Q > L` inspection.

### CP3: atomic custody transition
Exactly one assembly-owned primitive mutation plus receipt.

### CP4: packed trace oracle
Exact two-bit finite-prefix recording for differential verification and certificates.

### CP5: transient primitive / retained local Orthad
The primitive mutates custody and the recovered active-axis state, then is discarded. Wordless snapshots resume exactly.

## Next

### CP6: canonical retained-state persistence
- serialize custody plus retained axes, not a mandatory flat word;
- versioned canonical bytes;
- checksums and corruption rejection;
- save/load/continue equivalence;
- crash boundary definition;
- optional trace stored separately when requested.

### CP7: wide arithmetic and structural storage
- multi-limb pair products;
- no assembly allocation;
- deterministic caller provisioning;
- retained-axis growth without duplicate mutation;
- no reintroduction of word authority.

### CP8: packed one-zone world core
Entity slots, generational handles, typed intents, deterministic commit, and replay hash.

### CP9: atomic world plus primitive/Orthad transaction
World mutation and an admitted retained-state transition commit together without a cadence.

### CP10: complete dual-chart Orthad integration
Begins only after the exact pairing, opposed-chart, and directed-transfer recurrences are recovered or derived. No placeholder matrices are permitted.
