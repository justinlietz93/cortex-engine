# Cortex documentation authority migration report

**Date:** 2026-07-18  
**Checkpoint:** OI-0  
**Result:** PASS, closeout correction applied

## Outcome

The repository now has one active architecture tree at `docs/architecture/`.
Its center of gravity is the full retained lifted object:

`(Xi, P, OmegaPlus, OmegaMinus, TransferPlusToMinus, TransferMinusToPlus)`.

The Orthad v1.3 rule lock is the current mathematical authority. The July 17
implementation handoff supplies the exact implementation contract, derivations,
reference code, and validation oracles. CP0 through CP20 remains the executable
regression substrate and historical evidence.

## Migration completed

- Moved the Cortex engine v4 family into historical canon.
- Moved the VDM Cortex ADR family into historical canon.
- Moved the CP0 through CP20 retrospective into historical canon.
- Preserved the pre-migration root README and original QBL development
  documentation as byte-identical historical copies.
- Copied the Orthad implementation handoff, Orthad v1.3 migration, and Fable 5
  material into classified research-input trees while retaining the Orchestra
  originals.
- Classified the nested Cortex project as workflow provenance, not a second
  active root.
- Created nine accepted foundation ADRs and four accepted deferral ADRs.
- Amended ADR-0003 to require immutable pre-tick sibling computation and
  `Xi_t` operator self-emission.
- Accepted the three implementation decisions required before OI-1: canonical
  fingerprint encoding, exact arithmetic, and runner execution semantics.

## Proposal handling

Fable's tiered persistence, zero-byte view storage, bit-window selector, and
global query-whitelist proposals are not production decisions. ADR-0010 through
ADR-0013 defer them and define the evidence and negative controls required for
future adoption.

## Acceptance evidence

| Check | Result |
|---|---|
| Active documentation makes no claim that the completed Orthad mathematics is missing | PASS |
| Historical v4, VDM, retrospective, root narrative, and QBL docs compare byte-for-byte with the input ZIP | PASS |
| One active architecture directory and one ADR index | PASS |
| Forward ADRs begin from all six retained components | PASS |
| `B` refinement is explicitly derived from `q_t`, never `q_(t+1)` | PASS |
| No transition or runner API accepts an operator | PASS |
| Fingerprint, exact arithmetic, and runner semantics decided before OI-1 | PASS |
| Nested Cortex copy classified as immutable workflow provenance | PASS |
| Orthad v1.3 manifest | PASS |
| Expanded implementation-handoff checksum inventory, 221 files | PASS |
| Documentation checksum inventory, 435 files | PASS |
| QBL package manifest, 502 files | PASS |
| QBL native CP0 through CP20 tests and authority audits via `make check` | PASS |
| Active Markdown links and status-language audit | PASS |

The supplied implementation-handoff `MANIFEST.json` references five packaged
ZIP filenames while the repository input retains those packages as expanded
directories. That source manifest remains unchanged. The supplemental expanded
manifest verifies the actual retained form.

Rust workspace tests were not executed in this environment because the `cargo`
binary is unavailable. No Rust source or behavior was changed by this
documentation migration; the native CP0 through CP20 regression suite passed.

## Next gate

OI-1 may begin with `orthad-core`, `orthad-arithmetic`, the private
six-component aggregate, the exact word, canonical fingerprint encoding, one
immutable pre-tick transition, and the deterministic runner. Deferred storage
and optimization proposals are outside OI-1 unless a superseding ADR is
accepted.
