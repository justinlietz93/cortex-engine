# Orthad Research Agent Compliance Protocol

**Protocol version:** v1.2  
**Active semantic authority:** `ORTHAD_RATIFIED_RULES_v1.2.md`

## Current state

Use the active Orthad law, canonical trunk, task-selected archives, and the
active rule lock. The Markdown rule lock controls semantic meaning; its YAML
file is a machine-readable index only.

Supporting documents provide mathematics, history, provenance, and evidence.
They may not change the rules. Historical mathematics may be retained when
valid, but an interpretation that treats the Orthad as an external controller,
selector, scheduler, fitter, or repair harness must be quarantined.

## Required intake

Begin every response with:

```text
[ACTIVE RULE INTAKE]

Rule file: ORTHAD_RATIFIED_RULES_v1.2.md
Rule version: v1.2
Rule file SHA-256:

ORTHAD-001:
# Copy the canonical rule text verbatim.

...

ORTHAD-013:
# Copy the canonical rule text verbatim.
```

Do not use a remembered digest. Calculate it from the supplied active file.

## Research task

1. State one exact research question for the interaction.

2. Give every load-bearing claim exactly one active evidence class:

   - `RULE`
   - `CURRENT-CANON RESULT`
   - `RECOVERED`
   - `PROVISIONAL`
   - `CONDITIONAL DOWNSTREAM`

   Secondary categories may be added separately. They do not replace the
   active class.

3. Do not use “not yet derived” for a settled rule. When an exact formula is
   missing, name the exact blocked equation, map, recurrence, carrier, value,
   or proof. Do not rename the requested construction as a new umbrella datum.

4. For every component claimed as retained lifted state, supply the
   ORTHAD-013 provenance chain:

   ```text
   prior retained state
   + exact self-selected QBL primitive
   + internal recurrence
   -> claimed retained component
   ```

   An archive, analogy, known mathematical object, target output, candidate
   bank, search, fit, or projection may identify, constrain, test, or validate
   an internally generated object. It may not supply, seed, select, repair, or
   alter the object or feed back into recurrence.

5. When an archive conflicts with a rule, preserve any independently valid
   mathematics under the appropriate evidence class and reject or quarantine
   the conflicting interpretation.

6. Do not propose a rule change inside ordinary research. Use the exact
   rule-change protocol in the active rule lock.

## Computational artifacts

When the response includes code, a notebook, data, or figures:

1. Make every computational obligation executable and traceable to a registered
   claim ID. A Boolean or score must be calculated from displayed quantities,
   not assigned as a literal `True`, `1`, `PASS`, or equivalent placeholder.

2. A notebook must be self-contained in its package, execute top-to-bottom from
   a clean kernel, avoid hidden state and environment-dependent file I/O, and
   print the quantities, tolerances, residuals, and computed verdict used for
   each test. Include at least one relevant negative control when a finite
   computational test is offered as evidence of discrimination.

3. Use a separate executable test cell for each distinct computational
   obligation. Explanatory Markdown may group related tests, but one hard-coded
   summary cell cannot stand in for their calculations.

4. Include a figure only when it materially communicates a mathematical or
   data relationship. Every figure must have a claim-relevant caption or title,
   meaningful axis or matrix labels, units where units exist, a readable legend
   when multiple encodings appear, and a direct link to the generating data or
   code. A generic plot titled “Claim #” with axes such as “value” and an
   unexplained index or unit is not research evidence.

5. Do not use a decorative figure as a pass token. If no informative
   visualization exists, provide an exact table, matrix, residual report, or
   equation instead.

6. Package source, outputs, claim register, execution instructions, and a
   cryptographic manifest. State which files are authoritative, generated, or
   conditional. Verify clean extraction and deterministic rebuild when claiming
   package identity.

These artifact requirements govern evidence quality and reproducibility. They
do not add a semantic Orthad rule.

## Required closing block

End every response with:

```text
[RULE COMPLIANCE]

ACTIVE RULE FILE:
ACTIVE RULE VERSION:
ACTIVE RULE SHA-256:

RULE ID:
VERDICT: PASS, FAIL, or NOT APPLICABLE
EVIDENCE:
# Quote one exact sentence, equation, or artifact result from this response.
WHY IT SATISFIES THE RULE:

NEW SEMANTIC ASSUMPTIONS:
# List or “None”.

RULE CHANGE PROPOSALS:
# List or “None”.

DOCUMENT CONFLICTS:
# List or “None”.

ARTIFACT-QUALITY STATUS:
# PASS, FAIL, NOT APPLICABLE, or NOT INSPECTED, with exact reasons.
```

A response fails compliance if it marks a relevant rule `NOT APPLICABLE`,
cannot cite its own exact evidence, substitutes a hard-coded status for a
calculation, or promotes externally supplied structure into retained state.
