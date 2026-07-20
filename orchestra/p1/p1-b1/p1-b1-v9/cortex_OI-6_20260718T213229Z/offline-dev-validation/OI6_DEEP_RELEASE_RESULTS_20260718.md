# OI-6 deep release results

**Date:** 2026-07-18  
**Gate:** M7 deep aggregate oracle  
**Result:** accepted reference reproduced; rebuilt target validation command retained

The release gate compiles the standalone Rust validator and the retained v22 C
runner from source, executes one billion self-emitted ticks in each, and
compares their outputs with the accepted reference artifacts.

Locked expected results:

```text
ticks = 1000000000
B + Q + L = 1000000000
L checkpoints = 26
threshold ambiguities = 0
completed-layer mutation residual = 0
DEEP_RUN_1B SHA-256 = a765a7c1015eba2ba4df4e1eefc0e9be86af8df5488e8c620a1cbbaa9ba9b694
L_CHECKPOINTS SHA-256 = 928adb2b58014ddab0e4c788e4b815ae06fc5d4ae6db6d8e594be23760cecbbd
```

The fresh C repackaging run completed in 5.201654803 seconds and reproduced the
checkpoint CSV byte-for-byte. The repackaging container does not contain a
Rust toolchain, so the standalone Rust source and the engine example must be
recompiled by the same Rust 1.77 target validation used for the workspace:

```bash
bash offline-dev-validation/oi6_deep_release_validation.sh
cd orthad-engine
cargo test --workspace --all-targets
cargo test --workspace --doc
```

Any difference blocks acceptance of the rebuilt container. The compact deep
gate remains offline validation only and has no engine dependency or runtime
authority.
