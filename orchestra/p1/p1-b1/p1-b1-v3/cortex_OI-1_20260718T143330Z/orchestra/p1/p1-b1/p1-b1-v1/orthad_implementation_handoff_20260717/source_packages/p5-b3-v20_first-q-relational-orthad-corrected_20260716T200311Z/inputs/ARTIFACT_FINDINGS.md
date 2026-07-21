# Artifact findings

| Surface | Finding | Authority class | Disposition |
|---|---|---|---|
| Manifest and archive | 39/39 valid; deterministic rebuild exact | ARTIFACT REQUIREMENT | PASS |
| Source result | Fresh calculation matches packaged JSON; 14/14 checks | ARTIFACT REQUIREMENT | PASS |
| Notebook execution | 12 code cells; 12 PNG outputs; zero errors | ARTIFACT REQUIREMENT | PASS |
| V20Q001 cell | Theta omitted from exact-state computation and acceptance tuple | ARTIFACT REQUIREMENT | FAIL |
| V20Q001 figure | Heterogeneous state coordinates on one axis; theta and W omitted | ARTIFACT REQUIREMENT | FAIL |
| V20Q012 cell | Hard-coded tautologies rather than dependency-driven calculation | ARTIFACT REQUIREMENT | FAIL |
| V20Q012 figure | Decorative pass counter | ARTIFACT REQUIREMENT | FAIL |
| Claim register | First-Q theorem and general all-prefix claim merged | AUDIT METHOD / EVIDENCE CLASS | FAIL |
| Trace | Requested exact trace absent | ARTIFACT REQUIREMENT | FAIL |
| Source closure | Bounded source excerpts and assumption lock absent | ARTIFACT REQUIREMENT | FAIL |

No figure is required for an exact finite state or a list of Boolean
obligations. Exact tables are the preferred repair.
