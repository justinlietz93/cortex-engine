# Decision Status After RST Scheduler Correction

## Retained

| Area | Status |
|---|---|
| Rust native implementation | Retained |
| Specialized world data stores | Retained |
| Struct-of-arrays active state | Retained |
| Stable object keys and generational handles | Retained |
| Typed mutation protocol | Retained |
| Atomic validate/commit boundary | Retained |
| Explicit capacity and overflow | Retained |
| Zone-local ownership and boundary messages | Retained |
| Canonical persistence and replay | Retained |
| Sparse worksets and packed connectome target | Retained |
| Deterministic single-threaded reference | Retained |

## Revoked or suspended

| Decision | Status | Reason |
|---|---|---|
| ADR 0018: phase-aligned 64 Hz Xi execution | Rejected | Imports RST cadence as Xi authority |
| One Xi transition per accepted world tick | Rejected | Arbitrary scheduler coupling |
| KappaBoundary every four world ticks | Rejected | Derived from legacy harness cadence |
| CarryArticulation every 64 world ticks | Rejected | Derived from legacy harness cadence |
| Generation admission on legacy carry | Rejected | World generation cannot depend on unearned Xi semantics |
| ADR 0015 activation lanes | Suspended | Lane meanings depend on the rejected semantic surface |
| ADR 0023 Xi-routed vertical slice | Reopened | Golden timeline is legacy-harness-specific |
| Xi corridor generator and golden surface | Quarantined | Deterministic fixture, not canonical Xi-generated world law |

## Normative precedence

For v4:

1. `SEMANTIC_CORRECTION_RST_SCHEDULER.md`
2. `spec/WORLD_EXECUTION_CONTRACT_V0.md`
3. `spec/XI_INTEGRATION_BLOCKER.md`
4. `spec/world_core_v0.toml`
5. retained world-core ADRs
6. all v3 material, which is provenance only

## Current completion overlay

The full lifted object and complete Orthad recurrence are accepted current-canon results and are **READY FOR INTEGRATION**. The v4 rejection of RST scheduling remains binding; completion does not restore any 4/64 cadence or give the Orthad primitive-selection authority.
