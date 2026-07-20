# Artifact Validity Gate

```text
ARTIFACT_VALIDITY_GATE: FAIL
```

## Mechanical checks that pass

- Operator archive SHA-256 matches the declared value.
- Manifest verification: 39/39.
- Source calculation: 14/14 checks pass.
- Packaged JSON matches the fresh calculation exactly.
- Notebook re-execution: 12 code cells, 12 inline PNG outputs, zero errors.
- Individual figures: 12/12 regenerate byte-identically.
- Deterministic archive rebuild: byte-identical.

## Load-bearing failures

1. V20Q001 claims the exact Xi_2 state but does not compute or compare theta.
2. The V20Q001 bar chart combines A, u, v, k, and j on one axis, omits theta
   and W, and adds no valid evidence beyond an exact state table.
3. V20Q012 hard-codes self-equalities and constant comparisons instead of
   consuming the preceding computed claim outputs.
4. The V20Q012 figure is a pass-counter chart, which the scientific artifact
   gate expressly rejects.
5. The claim register merges the proved first-Q theorem with an unproved
   general all-prefix Q recurrence.
6. The package omits the requested exact step trace and lacks a complete
   assumption/provenance closure surface for its load-bearing source claims.

These defects are bounded and repairable. They prevent ADOPT until the
corrected package is submitted.
