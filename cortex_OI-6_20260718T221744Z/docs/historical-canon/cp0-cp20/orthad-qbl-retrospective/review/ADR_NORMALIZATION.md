# ADR normalization proposal

## Finding

The CP20 tree contains two files numbered ADR-0033, no ADR-0034, and no dedicated ADR for CP16 streamed cross-zone handoff. Later numbers are therefore chronologically compressed.

## Recommended policy

Preserve the accepted decision text, normalize the identifiers once, and record aliases so old links remain traceable.

| Current file | Canonical identifier | Action |
|---|---|---|
| ADR-0033-BOUNDED-REGIONAL-ACTIVE-FRONTIER.md | ADR-0033 | keep |
| ADR-0033-CALLER-PROVISIONED-WIDE-PHASE-STATE.md | ADR-0034 | rename and update references |
| ADR-0035-COMBINED-LOCAL-CELL-SNAPSHOTS.md | ADR-0035 | keep |
| ADR-0036-VERSION-TAGGED-PRESENTATION-EFFECTS.md | ADR-0036 | keep |
| ADR-0037-DETERMINISTIC-IMPURE-COMPLETION-ADMISSION.md | ADR-0037 | keep |
| ADR-0038-NARROW-PLAYABLE-STREAMED-WORLD-SLICE.md | ADR-0038 | keep |
| missing CP16 ADR | ADR-0039 | add `STREAMED-CROSS-ZONE-HANDOFF` |
| ADR-0039-EVICTABLE-ORIGIN-RETURN-JOURNEY.md | ADR-0040 | rename |
| ADR-0040-RETAINED-MULTI-ZONE-ROUTE-CUSTODY.md | ADR-0041 | rename |
| ADR-0041-BRANCHING-ROUTE-GRAPH-CUSTODY.md | ADR-0042 | rename |
| ADR-0042-BOUNDED-MULTI-TRAVELER-GRAPH-OCCUPANCY.md | ADR-0043 | rename |

## Compatibility rule

Create `docs/ADR_INDEX.md` containing canonical IDs, former IDs, checkpoint, status, and filename. For one release cycle, keep small redirect stubs at renamed paths. Do not silently rewrite the historical CP archives; apply the normalization only on the post-review consolidation branch.

## Status hygiene

Every ADR should use one status vocabulary:

- Proposed
- Accepted
- Superseded by ADR-NNNN
- Deprecated

Several current ADRs omit a status or use checkpoint-specific phrasing. Normalize those fields without changing the accepted decisions.
