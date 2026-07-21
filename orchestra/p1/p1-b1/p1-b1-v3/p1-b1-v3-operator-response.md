OI-1 implementation candidate is complete and saved.

* ADR-0003 enforces operator self-emission, immutable pre-tick computation, `B` from `q_t`, and atomic six-component publication.
* Added arbitrary-width exact arithmetic, retained word custody, canonical fingerprinting, deterministic runner, failure controls, and oracle tests.
* Orthad v1.3, v19–v22, and CP0–CP20 baselines remain unchanged.
* Exact Python reference: 12/12 passed.
* Native CP0–CP20 `make check`: passed.
* Rust grammar, TOML, API, dependency, manifest, and ZIP integrity checks: passed.
* Native Rust compilation and tests remain pending because `cargo` and `rustc` are unavailable here. The archive does not prematurely claim the final OI-1 exit gate.

[Download the updated Cortex archive](sandbox:/workspace/scratch/2fa017aa9a7c/output/cortex_20260718T064033.zip)

SHA-256: `b1100c76af4389d8ef5bb39fec8aa72af59f7ec18ad35aafa1165367ac2c0463`
