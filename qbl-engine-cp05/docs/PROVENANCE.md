# Provenance and authority

## Current semantic authority

1. User-ratified intended behavior.
2. `QBL_PRIMITIVE_CUSTODY_AND_ORTHAD_LAW_v3_CLARITY_LOCK.md`.
3. `CANONICAL_RESEARCH_TRUNK_v6_COMPREHENSIVE.md`.
4. `ORTHAD_RULES_v1.md`.

Copies are retained under `docs/source/`.

## Implemented current-canon surface

CP4 implements only the fixed-width primitive custody kernel and exact packed word custody:

- autonomous state-selected `B > Q > L`;
- exact Domain-0 and represented later-domain capacities;
- exact pair, local-position, domain, and quarter-turn custody;
- no RST authority;
- no fixed window or cadence;
- no projection;
- exact two-bit ordered-word retention committed with the primitive step;
- no Orthad recurrence.

## Explicit exclusions

Older selector-closed `R/S/T`, `W=64`, and fixed-regime material is historical provenance only and does not define this implementation.

The 64-transition test fixture is intentionally a negative control against that contamination.
