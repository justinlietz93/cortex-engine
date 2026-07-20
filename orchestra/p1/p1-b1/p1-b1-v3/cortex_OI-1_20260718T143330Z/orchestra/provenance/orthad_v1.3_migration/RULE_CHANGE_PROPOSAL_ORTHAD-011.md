[RULE CHANGE PROPOSAL]

Rule ID:
ORTHAD-011

Current rule filename:
ORTHAD_RATIFIED_RULES_v1.2.md

Current rule version:
v1.2

Current rule SHA-256:
b0a6a4a389c9a90f335c6da90e2b7314773c78b7d85c5f48e7a603d4255bf1d1

Current exact text:

> ### ORTHAD-011 — Current upstream target
>
> **Canonical status statement**
>
> The current upstream research target is the exact clean all-prefix primary-pairing recurrence that determines, under every selected \(B\), \(Q\), and \(L\):
>
> - the updated common primary relation;
> - both simultaneous counter-oriented chart blocks;
> - both following directed transfer blocks;
> - the retained structural extension at \(L\).
>
> The carrier, seed, chart realization, transfer realization, and \(L\)-block values are subparts or proof obligations of that construction. They are not separate semantic questions about what the Orthad is.
>
> The Orthad-to-FQM provenance bridge is downstream. It is not part of the current pairing blocker.
>
> **Use of "not yet derived"**
>
> An agent may write "not yet recovered or derived" only for one exact formula, map, recurrence, carrier, value, or proof.
>
> It may not use that phrase to reopen a settled rule.
>
> **Violation examples**
>
> > It is not yet derived whether the Orthad selects the primitive.
> > It is not yet derived whether the two matrices mutate every step.
> > A halt predicate is another missing Orthad law.

Proposed exact text:

> ### ORTHAD-011 — Accepted primary-pairing recurrence
>
> **Canonical status statement**
>
> The exact clean primary-pairing recurrence is accepted. Under every selected \(B\), \(Q\), and \(L\) it determines:
>
> - the updated common primary relation;
> - both simultaneous counter-oriented chart blocks;
> - both following directed transfer blocks;
> - the retained structural extension at \(L\).
>
> The accepted construction is the v19–v22 arc:
>
> - v19 establishes the initial relation and first \(B\) (package SHA-256 `4037c8e961631ca4941401438f55d643f30976710d548d41db8e2b86a27b4b4a`);
> - corrected v20 establishes the first \(Q\) (package SHA-256 `73fc706f20a5c4a189f7c3ac0b72ef131a8a6f4d72a7c42544096928a6ad30bc`);
> - v21 establishes the first \(L\), the hierarchical relation grid, and the post-\(L\) \(B/Q\) transitions (package SHA-256 `f8724e35e531e70f5ea1b178a21ca4850819135dbe5bbcd3952fd86a05bf51ae`);
> - the generic multilayer model extends the same recurrence to every finite number of completed layers (bundle SHA-256 `b284e5c0a30fb57b771b14cc85441a11b02ea8466dca752b7c351358eddcf49f`);
> - v22 supplies the deep QBL, layer-growth, cardinality, and boundary-grammar oracles at one billion ticks (package SHA-256 `c3f5b81e93cc63766ce720f48b7e7e72cf3074cfbdcac5d07b25d17db740ef6a`).
>
> The recurrence law is defined for every finite prefix. Material verification is finite: exact chart and transfer maps are verified through the accepted finite checkpoints (initial state, first \(B\), first \(Q\), first \(L\), post-\(L\) \(B\), post-\(L\) \(Q\), second \(L\)); the billion-tick record verifies primitive selection, layer growth, and aggregate relation cardinalities only. The billion-tick aggregate runner is not evidence that full chart and transfer maps were materially evolved at that depth. Any implementation claiming depth must exercise the full maps through exact queries and fingerprints, per the accepted validation oracles.
>
> The carrier, seed, chart realization, transfer realization, and \(L\)-block values are accepted subparts of this construction. They are not separate semantic questions about what the Orthad is.
>
> The current upstream research targets are downstream of the accepted recurrence, including the Orthad-to-FQM provenance bridge and the standalone lifted-object engine build governed by the implementation handoff of 2026-07-17.
>
> **Use of "not yet derived"**
>
> An agent may write "not yet recovered or derived" only for one exact formula, map, recurrence, carrier, value, or proof.
>
> It may not use that phrase to reopen a settled rule, and it may not be applied to the accepted primary-pairing recurrence itself.
>
> **Violation examples**
>
> > It is not yet derived whether the Orthad selects the primitive.
> > It is not yet derived whether the two matrices mutate every step.
> > A halt predicate is another missing Orthad law.
> > The primary-pairing recurrence remains an open upstream blocker.

Reason:
The construction named as the upstream target has been delivered, Guardian-ratified, and independently verified. The v20 and v21 packages carry Guardian ratification certificates (p5-b3-v20_GUARDIAN_RATIFICATION.md; p5-b3-v21_GAURDIAN_RATIFICATION.md, issued 2026-07-17, status RATIFIED FOR RULE-FIDELITY HANDOFF). An independent execution audit on 2026-07-18 reproduced all five reference oracles byte-identically, reproduced the billion-tick v22 record from freshly compiled C source (all 21 fields, both word hashes, L-checkpoint CSV byte-identical), and re-derived the exact 10,000-tick primitive word from the written custody law alone (SHA-256 match against SLOW_FAST_CROSSCHECK). Retaining "target" status for a delivered construction creates the exact status ambiguity recorded as the top risk in the work-mode handoff of 2026-07-17.

What this newly permits:
Agents may treat the primary-pairing recurrence as accepted mathematics, cite the v19–v22 packages as its provenance, and proceed with downstream work (standalone engine build, Orthad-to-FQM bridge) without re-deriving or re-opening the recurrence.

What this newly forbids:
Describing the primary-pairing recurrence as an open target, blocker, or "not yet derived" item. Claiming material deep-tick chart/transfer evolution on the basis of the aggregate billion-tick record alone.

Supporting evidence:
- orthad_implementation_handoff_20260717 (ACCEPTED_RESULTS.md, VALIDATION_ORACLES.md, SOURCE_INDEX.md with the five package SHA-256s listed above)
- p5-b3-v20_GUARDIAN_RATIFICATION.md; p5-b3-v21_GAURDIAN_RATIFICATION.md
- v22 FINAL_VERIFICATION.json; DEEP_RUN_1B_gcc.json; DEEP_RUN_1B_clang.json; SLOW_FAST_CROSSCHECK.json
- Independent execution audit of 2026-07-18: all oracles reproduced; 1B-tick run reproduced from source; selector re-implemented from the custody law text alone with exact word agreement.

Supporting documents affected:
- CANONICAL_RESEARCH_TRUNK_v6.3_RULE_LOCKED.md — sections 15.4 ("Intended but not fully typed"), 15.5 ("Current upstream blocker"), 15.6 framing, and the closing target-object paragraph; see staged replacement in TRUNK_15.5_STAGED_REPLACEMENT.md.
- ORTHAD_RATIFIED_RULES_v1.2.yaml — regenerate after ratification.
- orthad_work_mode_handoff_20260717 — the recorded status ambiguity (top_risk in 01_state_snapshot.json) resolves to: "fully operational" refers to the accepted v19–v22 recurrence.
- Guardian instructions, Operator protocol, Auditor protocol, certificate template — wherever ORTHAD-011 target language is quoted.

Existing claims affected:
None reversed. All accepted results in ACCEPTED_RESULTS.md stand unchanged. The change is status promotion of an already-delivered construction, not a semantic alteration of any recurrence law.

Migration required:
Yes. Per protocol: increment lock to v1.3; preserve replaced text and the user's exact ratifying statement in the changelog; correct version metadata; regenerate the YAML index; verify identical ordered rule IDs and evidence classes; record the new Markdown SHA-256; propagate to trunk (v6.4) and dependent control documents; retire v1.2 from active intake; rescore current submissions under v1.3.
