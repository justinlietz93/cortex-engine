Good. That instruction points the work agent at the correct transition: **stop treating CP0–CP20’s development assumptions as the active architecture, preserve them as history, and build the new implementation record from the completed lifted object and Orthad.**

The attached zip appears to be the **input state before that work is finished**. I found one important structural issue the agent needs to resolve:

* The repository root still contains the old Cortex narrative, including statements that the primary relation, opposed charts, and transfers are “still-underived.”
* The nested copy at
  `orchestra/p1/p1-b1/p1-b1-v1/cortex/`
  contains the corrected integration-ready language.
* Both trees currently look authoritative.

So the migration cannot only move some ADR files. It needs to establish **one active Cortex root** and classify the nested project copy, old packets, retrospective, and old ADR families as either source input or historical provenance.

The finished result should have this separation:

```text
cortex/
├── docs/
│   ├── architecture/
│   │   ├── README.md
│   │   ├── ADR-0001-...
│   │   ├── ADR-0002-...
│   │   └── ...
│   ├── historical-canon/
│   │   ├── README.md
│   │   ├── cp0-cp20/
│   │   ├── cortex-engine-docs-v4/
│   │   ├── vdm-cortex-engine/
│   │   └── migration-map.md
│   └── research-inputs/
│       ├── orthad-implementation-handoff/
│       └── fable-observations/
├── qbl-engine-cp20/
└── README.md
```

The exact folder names may differ, but the authority boundary should be that clear.

The new ADR sequence should begin from the actual current object:

[
\widehat{\Xi}_t =
\left(
\Xi_t,
P_t,
\Omega_t^+,
\Omega_t^-,
T_t^{+\to-},
T_t^{-\to+}
\right)
]

and not from the recovered local-axis kernel alone.

At minimum, I would expect the forward ADR set to establish:

1. **Canonical source authority**
   The implementation handoff and current Orthad rule lock override historical CP documents where they conflict.

2. **Full lifted-state ownership**
   Which crate or kernel owns every retained component of (\widehat{\Xi}_t).

3. **Atomic primitive execution**
   One internally selected (B), (Q), or (L) updates custody, relation hierarchy, both charts, and both transfers in the same tick.

4. **Exact representation and reconstruction**
   Storage may be lazy or compressed only where every point, relation, chart image, and transfer image remains exactly reconstructible.

5. **Persistence and residency**
   How the full lifted object extends CP12/CP17 snapshots without confusing memory residency with simulation authority.

6. **Cortex boundary**
   Cortex may consume exact Orthad results but may not choose primitives or mutate Orthad through a gameplay scheduler.

7. **World admission contract**
   The lawful mapping from exact Orthad state into admitted world operations, clearly separated from the already-complete Orthad recurrence.

8. **Migration and regression gates**
   CP0–CP20 behavior remains testable while obsolete `NotDerived` and proxy surfaces are replaced.

9. **Implementation checkpoints**
   A sequence resembling core state → exact views → persistence → Cortex port → deep validation, without treating Fable’s proposed details as already ratified.

Fable 5’s documents should enter as **engineering observations and proposals**, not as architecture decisions. In particular, the proposed tiered persistence, zero-byte chart storage, bit-window selector optimization, and query whitelist each need an ADR decision and exact negative controls before adoption.

The acceptance test for the documentation migration is simple:

```text
Active documentation:
    no claim that the completed Orthad mathematics is missing

Historical documentation:
    preserved unchanged or clearly annotated as superseded

Repository authority:
    one active architecture tree

Forward ADRs:
    derive implementation decisions from the full lifted object
```

When the work agent returns its changes, the main thing to inspect is not how many ADRs it wrote. It is whether it actually replaced the old architectural center of gravity with the complete lifted object, while preserving CP0–CP20 as executable substrate and historical evidence rather than present mathematical authority.
