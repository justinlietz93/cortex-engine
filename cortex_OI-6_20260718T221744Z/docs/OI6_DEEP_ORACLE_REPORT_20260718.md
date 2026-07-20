# OI-6 deep-oracle report

**Date:** 2026-07-18  
**Gate:** M7  
**Reference authority:** accepted Orthad v22 deep-execution outputs under the v1.3 rule lock

## Locked artifacts

| Artifact | SHA-256 |
|---|---|
| `DEEP_RUN_1B_gcc.json` | `a765a7c1015eba2ba4df4e1eefc0e9be86af8df5488e8c620a1cbbaa9ba9b694` |
| `L_CHECKPOINTS_gcc.csv` | `928adb2b58014ddab0e4c788e4b815ae06fc5d4ae6db6d8e594be23760cecbbd` |

The CSV contains its header plus 26 completed-layer records. The final record
is the L transition at tick 982,642,906. The final one-billion-tick summary
then retains layer 26 as active.

## Exact final state

| Field | Value |
|---|---:|
| ticks | 1,000,000,000 |
| B | 590,234,483 |
| Q | 409,765,491 |
| L | 26 |
| A | 26 |
| k | 7,112,339 |
| j | 409,765,518 |
| active points | 10,244,757 |
| completed points | 579,989,780 |
| total points | 590,234,537 |
| within edges | 56,117,160,690,039,612 |
| directed cross placements | 236,142,486,697,290,608 |
| total relation entries | 292,259,647,387,330,220 |
| chart point entries | 590,234,537 |
| transfer entries per direction | 590,234,537 |
| word hash A | `8edf5369b510d266` |
| word hash B | `d3859d4775f7288a` |
| threshold ambiguities | 0 |
| completed-layer mutation residual | 0 |

The first 64 self-emitted primitives are:

```text
BQQBBBQBQBBQBBLBQBQBBQBQBBQBQBQBBQBQBBQBQBBBLQBQBBQBQBBQBQBBQBQB
```

## Reproduction contract

The OI-6 release script requires the standalone Rust implementation and a
freshly compiled accepted C implementation to reproduce these values. A
failure in either path blocks the release. The C output is normalized only for
object-key order and insignificant whitespace; no numeric or string value is
rewritten.

This report makes no claim that the complete charts and transfers were
materialized at one billion ticks. Their exactness is established by the full
finite checkpoints and typed-query controls, as required by the v1.3 rule
lock.
