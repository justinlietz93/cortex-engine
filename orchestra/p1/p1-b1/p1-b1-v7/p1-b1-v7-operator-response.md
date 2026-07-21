OI-4 is implemented and packaged.

Key results:

* ADR-0019 establishes the read-only Cortex capability boundary.
* `cortex-port` can reach only `orthad-read-contract` and exact arithmetic.
* No runner, primitive, persistence, component setter, or host-cadence access.
* All 13 exact OI-2 queries are exposed with version and fingerprint binding.
* The legacy CP `InertXiPort` remains only in the frozen regression substrate.
* No Python exists under `orthad-engine/`.
* No world-admission policy was introduced.

Validation passed:

* Rust 1.85: 3 port, 4 arithmetic, 40 core, 3 contract tests
* 5 compile-fail controls
* Zero warnings
* CP0–CP20 native and Rust regressions
* Offline suites: 12/12, 11/11, 10/10, 12/12

Rust 1.77 target confirmation remains the OI-4 acceptance step.

[Download cortex_OI-4_20260718T185242Z.zip](sandbox:/workspace/scratch/2fa017aa9a7c/output/cortex_OI-4_20260718T185242Z.zip)

```text
/workspace/scratch/2fa017aa9a7c/output/cortex_OI-4_20260718T185242Z.zip
```

SHA-256:

```text
a28e69bfcf1602d1bcd3c551cf55aaf5a96b7bc5453f3c1e2b60c411056ffec0
```

The same timestamped package is also saved in your Library.
