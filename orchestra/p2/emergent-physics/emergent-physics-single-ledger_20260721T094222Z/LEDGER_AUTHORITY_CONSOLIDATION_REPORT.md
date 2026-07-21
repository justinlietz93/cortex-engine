# Ledger Authority Consolidation Report

Timestamp: `20260721T094222Z`

## Correction

The archive previously carried multiple top-level files that independently described current status and frontier. That duplicated authority and allowed drift.

## Single authority

`RESEARCH_LEDGER.md` is now the only archive-wide research-status authority.

The following former top-level authority files were removed:

- `CURRENT_CANON.md`;
- `CURRENT_STAGE.md`;
- `RESEARCH_HISTORY_LEDGER.md`;
- `RESEARCH_POSITION_MATRIX.md`;
- `SUPERSESSION_LEDGER.md`.

Their accepted content was consolidated into `RESEARCH_LEDGER.md`.

Specialized closure summaries were moved under `accepted-closures/`.

Package-local canon files remain package-local evidence summaries only.
