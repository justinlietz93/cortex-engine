# Orthad Rule Lock Changelog — v1.2

**Effective date:** 2026-07-13  
**Prior authority:** `ORTHAD_RATIFIED_RULES_v1.1.md`  
**Prior SHA-256:** `5d2092192a742d1471ec2512fd3387c4caf941bc21565a832b10a7d971c917df`  
**New authority:** `ORTHAD_RATIFIED_RULES_v1.2.md`

## Ratified semantic change

Version 1.2 preserves ORTHAD-001 through ORTHAD-012 verbatim (with
ORTHAD-010A and ORTHAD-010B counted separately) and adds one user-ratified
rule. The active set therefore contains 14 rule IDs:

- `ORTHAD-013 — Internal generativity and derivational closure`.

ORTHAD-013 requires every component claimed as retained lifted state to be
constructed autonomously from the lawful prior retained state, the exact
self-selected QBL word, and the internal recurrence. External mathematics may
identify, describe, constrain, test, or validate an internally generated
structure; it may not supply, seed, select, repair, or alter that structure or
feed back into recurrence.

The direct user confirmation on 2026-07-13 — “okay i added the new rule” — is
the ratification event for this addition.

## Editorial corrections included in the v1.2 control set

These changes do not add semantic rules:

1. The Markdown header now identifies the file as active version `v1.2` rather
   than retaining the stale `v1.1` header.
2. Duplicate section numbering after ORTHAD-013 is corrected.
3. The YAML mirror now parses, identifies version `v1.2`, declares 13 rules,
   lists the five active evidence classes, and states that the Markdown file is
   authoritative.
4. Role instructions now point to v1.2 and explicitly test ORTHAD-013.
5. Guardian certificates use the unambiguous filename
   `<INTERACTION_ID>_GAURDIAN_RATIFICATION.md`.
6. Operator and Auditor protocols now define notebook, figure, code, and
   package evidence-quality checks without turning those workflow checks into
   new Orthad semantics.

## Supersession map

| Prior document | Active replacement | Scope |
|---|---|---|
| `ORTHAD_RATIFIED_RULES_v1.1.md` | `ORTHAD_RATIFIED_RULES_v1.2.md` | Semantic authority |
| `ORTHAD_RATIFIED_RULES_v1.1.yaml` | `ORTHAD_RATIFIED_RULES_v1.2.yaml` | Machine-readable index |
| `QBL_PRIMITIVE_CUSTODY_AND_ORTHAD_LAW_v2.2_RULE_LOCKED.md` | `QBL_PRIMITIVE_CUSTODY_AND_ORTHAD_LAW_v2.3_RULE_LOCKED.md` | Supporting custody law |
| `CANONICAL_RESEARCH_TRUNK_v6.2_RULE_LOCKED.md` | `CANONICAL_RESEARCH_TRUNK_v6.3_RULE_LOCKED.md` | Supporting research/provenance intake |
| `ORTHAD_RULE_GUARDIAN_INSTRUCTIONS_v1.2.md` | `ORTHAD_RULE_GUARDIAN_INSTRUCTIONS_v1.3.md` | Guardian workflow |
| `ORTHAD_RESEARCH_AGENT_COMPLIANCE_v1.1.md` | `ORTHAD_RESEARCH_AGENT_COMPLIANCE_v1.2.md` | Operator workflow |
| `ORTHAD_RESEARCH_AUDITOR_COMPLIANCE_v1.1.md` | `ORTHAD_RESEARCH_AUDITOR_COMPLIANCE_v1.2.md` | Auditor workflow |
| `ORTHAD_RULE_CHANGE_PROTOCOL_v1.1.md` | `ORTHAD_RULE_CHANGE_PROTOCOL_v1.2.md` | Future rule migration workflow |
| `SUPPORTING_DOCUMENT_CONFLICT_RESOLUTION.md` | `SUPPORTING_DOCUMENT_CONFLICT_RESOLUTION_v1.2.md` | Cross-document migration record |

Earlier files remain historical records. They must not be used as active
scoring authority after this migration.
