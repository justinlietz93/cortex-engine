# Research inputs

This tree contains inputs to the active architecture, classified by authority.

| Input | Classification | Use |
|---|---|---|
| [`orthad-rule-lock-v1.3/`](orthad-rule-lock-v1.3/) | Current user-ratified rule lock | Highest authority for retained Orthad rules and the accepted status of ORTHAD-011 |
| [`orthad-implementation-handoff/`](orthad-implementation-handoff/) | Accepted mathematical implementation source | Governs the concrete lifted object, exact recurrence, scope, reference code, and validation oracles under ADR-0001 |
| [`fable-observations/`](fable-observations/) | Engineering observations and proposals | Supplies evidence and candidate designs; does not decide architecture |

The v1.3 migration promotes ORTHAD-011 from an upstream target to an accepted
primary-pairing recurrence without changing the recurrence law. Some source
packages inside the handoff preserve pre-closure language for provenance. Read
the v1.3 rule lock and the handoff's top-level contract first. Active
implementation decisions live in `../architecture/`.

`IMPLEMENTATION_HANDOFF_EXPANDED_MANIFEST_SHA256.txt` verifies the expanded
handoff form retained in this repository without rewriting its supplied
archive-oriented manifest.
