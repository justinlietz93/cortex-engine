# Ledger Custody Rule

The archive ledger is the authoritative entry point for Cortex Engine emergence work.

Every new accepted package updates these files in the same release transaction:

- `CURRENT_STAGE.md`
- `CURRENT_CANON.md`
- `LATEST_PACKAGE.txt`
- `RESEARCH_HISTORY_LEDGER.md`
- `ARCHIVE_HISTORY_LEDGER.json`
- `ARCHIVE_INDEX.json`
- `ARCHIVE_VALIDATION_STATUS.txt`
- `ARCHIVE_MANIFEST_SHA256.txt`

The package bodies remain the evidence authority. The top-level ledger summarizes their accepted results and exact authority scope so later work begins from the complete research position.

Every package release passes the ledger synchronization gate:

1. `LATEST_PACKAGE.txt` names the current accepted package.
2. `CURRENT_STAGE.md`, `CURRENT_CANON.md`, `ARCHIVE_INDEX.json`, and `ARCHIVE_HISTORY_LEDGER.json` name the same package.
3. `RESEARCH_HISTORY_LEDGER.md` contains every accepted stage through the current stage.
4. Completed structures remain listed as completed.
5. The open frontier contains only work not already established by an accepted package body.
6. Supplemental packages have an explicit authority scope.
7. Loose conversation exports and repository snapshots stay outside the research archive.
8. The top-level manifest is regenerated after every ledger update.

The constructive research rule remains:

\[
\text{lifted-object generation}
\rightarrow
\text{native structural extraction}
\rightarrow
\text{native observable}
\rightarrow
\text{external verification and recognition}.
\]
