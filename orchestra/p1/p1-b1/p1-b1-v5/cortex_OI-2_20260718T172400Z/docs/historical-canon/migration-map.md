# Documentation migration map

**Migration date:** 2026-07-18

| Former location or surface | New classification/location | Preservation treatment | Active replacement |
|---|---|---|---|
| Root `README.md` before migration | `cp0-cp20/ROOT_README_PRE_MIGRATION.md` | Byte-preserved copy from the input ZIP | Repository `README.md` plus `docs/architecture/README.md` |
| `docs/orthad_qbl_cp0_cp20_retrospective_package/` | `cp0-cp20/orthad-qbl-retrospective/` | Directory moved without content edits | ADR-0008 and the OI roadmap |
| Original `qbl-engine-cp20/README.md` and `docs/` | `cp0-cp20/qbl-engine-documentation-snapshot/` | Byte-preserved pre-migration snapshot | Active ADR sequence; live QBL tree remains the tested substrate |
| `docs/cortex_engine_docs_v4/` | `cortex-engine-docs-v4/` | Directory moved without content edits | Active ADR sequence indexed in `docs/architecture/README.md` |
| `docs/vdm-cortex-engine/` | `vdm-cortex-engine/` | Directory moved without content edits | Active ADR sequence indexed in `docs/architecture/README.md` |
| Root `archive.zip` | Root, historical imported archive | Left unchanged to preserve its package identity | None |
| `orchestra/p1/p1-b1/p1-b1-v1/cortex/` | Orchestra workflow provenance | Left unchanged; explicitly non-authoritative | Repository root and `docs/architecture/` |
| `orchestra/.../orthad_implementation_handoff_20260717/` | `docs/research-inputs/orthad-implementation-handoff/` | Copied; original retained | Governing mathematical input under ADR-0001 |
| `orchestra/provenance/orthad_v1.3_migration/` | `docs/research-inputs/orthad-rule-lock-v1.3/` | Copied; original retained | Current user-ratified rule authority under ADR-0001 |
| `orchestra/observations/` | `docs/research-inputs/fable-observations/` | Copied; original retained | Proposal intake under `DECISION_INTAKE.md` |

The live `qbl-engine-cp20/` package remains at repository root because its code
and tests are the regression substrate. Its local development documents are
not a second active architecture tree.
