# Test gap register

## Existing strengths

The accepted tree contains 20 native checkpoint test programs, 102 Rust unit tests, 721 native `assert()` calls, 16 static audit scripts, exhaustive primitive surfaces, sanitizer runs, static analysis, corruption and truncation controls, rollback tests, idempotence tests, and deterministic replay checks.

## High-priority gaps before productization

1. **Native concurrency evidence**
   Semantic commutativity is tested, but no threaded publication, memory ordering, race detector, or lock-free correctness test exists.

2. **Cross-language differential scenarios above CP12**
   Native and Rust implementations are each tested, but higher worldgraph scenarios do not use a shared serialized event corpus with byte/state fingerprint comparison across languages.

3. **Long-run randomized worldgraph workloads**
   Add deterministic generated sequences involving multiple travelers, evictions, stale versions, claims, provisioning changes, and replay.

4. **Decoder fuzzing**
   Exhaustive single-byte corruption is strong but not a substitute for structured fuzzing of length, field interactions, integer boundaries, and allocation/capacity edges.

5. **Crash consistency beyond local-cell replacement**
   Test interruption between snapshot write, fsync, rename, completion journal publication, and graph custody updates.

6. **Portability**
   No ARM64, big-endian, Windows, or macOS evidence exists. Current evidence supports x86-64 Linux.

7. **Performance regression discipline**
   Current benchmarks are directional single runs. Add warmup, repeated samples, median/p95, machine metadata, and explicit regression thresholds.

8. **Capacity-model stress**
   Current fixed maxima are small and checkpoint-oriented. Test boundary combinations across maximum nodes, edges, travelers, requests, objects, axes, and snapshot sizes.

## Medium-priority gaps

- Miri or equivalent Rust undefined-behavior checks around FFI wrappers.
- Sanitizer coverage for all supported compilers on a known-good runtime.
- Fault injection for filesystem errors and partial writes.
- Public API compile tests and semantic-version compatibility checks.
- Benchmark separation of initialization, fingerprinting, validation, and publication costs.
