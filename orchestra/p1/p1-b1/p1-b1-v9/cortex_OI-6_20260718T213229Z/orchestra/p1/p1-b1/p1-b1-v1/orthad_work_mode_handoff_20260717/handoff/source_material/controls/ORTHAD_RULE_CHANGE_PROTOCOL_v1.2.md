# Orthad Rule Change Protocol

**Protocol version:** v1.2  
**Current rule authority:** `ORTHAD_RATIFIED_RULES_v1.2.md`

A semantic rule changes only after explicit user ratification. Ordinary
research, audit, Guardian review, archive recovery, or supporting-document
cleanup cannot change a rule.

## Proposal form

Use exactly:

```text
[RULE CHANGE PROPOSAL]

Rule ID:
Current rule filename:
Current rule version:
Current rule SHA-256:
Current exact text:
Proposed exact text:
Reason:
What this newly permits:
What this newly forbids:
Supporting evidence:
Supporting documents affected:
Existing claims affected:
Migration required:
```

The proposing agent must continue using the current rule until the user
explicitly ratifies the proposed text. The Rule Guardian must score against the
current lock during that interval.

## Ratification record

Record the user's exact ratifying statement, date, affected rule ID, old and
new filenames, and the exact old/new text. Plain-language ratification is valid
when it unambiguously accepts the displayed change; do not rewrite the user's
words into a stronger claim.

## Mandatory post-ratification migration

After ratification:

1. increment the rule-lock version;
2. preserve the replaced text and the exact user statement in a changelog;
3. correct the Markdown version/status metadata;
4. regenerate and parse the machine-readable YAML index;
5. verify identical ordered rule IDs and active evidence classes;
6. calculate and record the new Markdown SHA-256;
7. update the custody law, canonical trunk, Guardian instructions, Operator
   protocol, Auditor protocol, and certificate template wherever the prior
   authority is named or the new rule creates a new check;
8. preserve older versions as historical records but remove them from active
   intake;
9. rescore the current research or audit submission under the new lock;
10. publish a manifest and validation report for the migrated control set.

## Current migration record

The user ratified ORTHAD-013 on 2026-07-13 with the statement “okay i added the
new rule.” Version v1.2 preserves ORTHAD-001 through ORTHAD-012 (counting
ORTHAD-010A and ORTHAD-010B separately) and adds ORTHAD-013, for 14 active rule
IDs total.

No other semantic change is implied by the v1.2 document cleanup.
