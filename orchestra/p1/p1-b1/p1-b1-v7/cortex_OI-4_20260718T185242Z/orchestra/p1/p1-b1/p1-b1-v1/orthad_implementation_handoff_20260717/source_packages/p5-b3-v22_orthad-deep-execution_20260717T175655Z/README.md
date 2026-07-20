# p5-b3-v22_orthad-deep-execution_20260717T175655Z

## Exact research question

Under the accepted generic multilayer Orthad recurrence, what retained structure and internally generated arithmetic grammar appear after 1,000,000,000 exact primitive ticks and across the first 10,000 completed-domain returns?

## What was executed

This package runs the accepted `B/Q/L` selector and the accepted generic Orthad state type:

```text
ordered completed-layer stack + one active layer
```

The native runner executes **1,000,000,000 individual self-selected primitive ticks**. It updates the exact compact retained state on every tick. It does not consume an externally supplied word and does not retain a flat word log. The first 64 letters are retained only as a finite external execution witness; the full run is represented by state, checkpoints, and two streaming hashes.

A second exact surface evaluates the same canonical boundary recurrence through **10,000 completed-domain returns** with outward-rounded 3,500-decimal-digit interval arithmetic. Every ceiling decision is interval-unique.

## Headline outputs

```text
B ticks: 590234483
Q ticks: 409765491
L ticks: 26
completed domains: 26
retained points: 590234537
within-layer strict edges: 56117160690039612
directed cross-layer placements: 236142486697290608
total retained relation entries: 292259647387330220
threshold ambiguities: 0

10,000-return carry SHA-256: fc5513fc2a00f50e6862b16ed8f628d4c2a2723f85116181ee5161cc1070b46a
carry frequencies: {'7': 2637, '8': 5042, '9': 2321}
finite canonical prefix realizes all affine words through length: 7
```

## Authoritative files

- `native/orthad_deep_runner.c`
- `src/orthad_multilayer_exact.py`
- `outputs/DEEP_RUN_1B_gcc.json`
- `outputs/L_CHECKPOINTS_gcc.csv`
- `outputs/GRAMMAR_10000_SUMMARY.json`
- `outputs/CANONICAL_CARRY_10000.txt`
- `outputs/CLAIM_REGISTER.json`
- `notebooks/20260717T175655Z_Orthad_Deep_Execution_executed.ipynb`
- `lean/OrthadDeepExecution.lean`

## Scope boundary

The billion-tick run is retained evolution. The grammar and primality tables are passive observations of internally generated state. They do not select, alter, or feed back into any primitive or retained component.
