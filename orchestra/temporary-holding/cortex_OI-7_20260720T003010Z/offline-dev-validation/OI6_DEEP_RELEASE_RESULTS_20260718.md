# OI-6 deep release results

**Date:** 2026-07-18  
**Gate:** M7 deep aggregate oracle  
**Result:** M7 exact outputs PASS; compile-warning correction applied; corrected-container target rerun required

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
checkpoint CSV byte-for-byte. The Rust target operator then compiled the full
engine workspace, including the engine characterization example, and passed
59 unit tests plus 7 compile-fail doctests without warnings. The retained
target record is `OI6_RUST_1_77_TARGET_RESULTS_20260718.md`.

The target operator then ran the standalone deep release script. Both
implementations reproduced all 26 L checkpoints and both locked files exactly:

```text
independent Rust CSV SHA-256 = 928adb2b58014ddab0e4c788e4b815ae06fc5d4ae6db6d8e594be23760cecbbd
independent Rust JSON SHA-256 = a765a7c1015eba2ba4df4e1eefc0e9be86af8df5488e8c620a1cbbaa9ba9b694
Rust elapsed seconds = 4.710334036
Rust ticks per second = 212299168.670
fresh C elapsed seconds = 5.350859501
fresh C ticks per second = 186885863.816
```

That passing run emitted one `unused_assignments` warning for incrementing the
ambiguity counter immediately before returning an error. The increment could
never reach output and had no semantic effect. The corrected release source
removes the inert assignment and compiles the standalone validator with
`-D warnings`, so any future compiler warning fails the gate. The corrected
container requires one final target rerun of this script.

The complete deep release command remains:

```bash
bash offline-dev-validation/oi6_deep_release_validation.sh
cd orthad-engine
cargo test --workspace --all-targets
cargo test --workspace --doc
```

Any difference or compiler warning blocks acceptance of the rebuilt container.
The compact deep gate remains offline validation only and has no engine
dependency or runtime authority.
