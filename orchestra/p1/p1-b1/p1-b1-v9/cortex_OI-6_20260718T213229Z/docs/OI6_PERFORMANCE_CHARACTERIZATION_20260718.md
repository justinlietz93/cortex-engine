# OI-6 performance characterization

**Date:** 2026-07-18  
**Status:** descriptive evidence, not a budget

## Two deliberately different measurements

OI-6 keeps aggregate deep recurrence and the full lifted engine separate.

The offline deep validator measures the compact aggregate fields accepted by
the v22 billion-tick oracle. It is suitable for a one-billion-tick drift gate,
but it is not the engine and cannot establish the cost of full exact state.

The engine example runs ordinary `LiftedState::tick` transitions, including
the retained word, exact point hierarchy, all six logical components,
validation, and canonical fingerprint publication:

```bash
cd orthad-engine
cargo run --release -p orthad-core --example oi6_characterize -- 1000
```

The tick count is explicit. The example reports B/Q/L counts, active and
completed points, packed-word bytes, canonical encoding bytes, final
fingerprint, elapsed time, and observed ticks per second.

## Interpretation rules

- A compact-validator throughput number is never reported as full-engine
  throughput.
- A local full-engine observation is not a latency SLO or capacity guarantee.
- Host, compiler, thermal state, allocator, and requested prefix must accompany
  any retained measurement.
- No observation authorizes a bit-window selector, zero-byte views, tiered
  persistence, dropped canonical component, or altered fingerprint encoding.
- Optimization requires a superseding ADR and exact positive and negative
  controls.

The accepted C aggregate runner was freshly rebuilt during the repackaging
check and completed one billion ticks in 5.201654803 seconds on that container,
or 192,246,513 observed aggregate ticks per second. This number characterizes
only that compact validation run.

The characterization example is compiled by `cargo test --workspace
--all-targets`; target operators may retain their own release-mode result next
to the OI-6 validation record without changing architecture authority.
