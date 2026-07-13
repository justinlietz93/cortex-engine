# Acceptance matrix

| Requirement | CP0 | CP1 | CP2 | CP3 | CP4 | CP5 | CP6.1 | CP7 | CP8 | CP9 | CP10 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Zero third-party Rust dependencies | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS by manifests |
| Assembly has no undefined symbols or syscalls | PASS | PASS | PASS | PASS | PASS | PASS | PASS | retained | retained | retained | retained |
| Exact autonomous `B > Q > L` | N/A | N/A | PASS | PASS | retained | retained | retained | unchanged | retained | retained per participant | retained per participant |
| Flat word required by live state | N/A | N/A | NO | NO | oracle only | NO | NO | NO | NO | NO | NO |
| Primitive discarded after atomic mutation | N/A | N/A | N/A | receipt | oracle | PASS | PASS | unchanged | PASS | receipt only | receipt only |
| Recovered local-Orthad mutation | N/A | N/A | N/A | N/A | N/A | PASS | retained | unchanged | coupled | retained per cell | retained per cell |
| First completed axis `i/4895` | N/A | N/A | N/A | N/A | N/A | PASS | retained | retained | retained | retained | retained |
| Canonical wordless primitive snapshot | N/A | N/A | N/A | N/A | N/A | in-memory | PASS | retained | retained | retained | retained |
| Fixed-capacity one-zone SoA | N/A | N/A | N/A | N/A | N/A | N/A | N/A | PASS | retained | retained | retained |
| Stable key plus generational handle | N/A | N/A | N/A | N/A | N/A | N/A | N/A | PASS | retained | retained | retained |
| No-work leaves authoritative state unchanged | N/A | N/A | N/A | N/A | N/A | N/A | N/A | PASS | PASS local | PASS pair | PASS frontier |
| Joint Phase plus world success commit | N/A | N/A | N/A | N/A | N/A | N/A | N/A | NO | PASS | retained | retained |
| World/Phase fault rollback | N/A | N/A | N/A | N/A | N/A | N/A | N/A | NO | PASS | retained and composed | retained across frontier |
| Independent local progression depths | N/A | N/A | N/A | N/A | N/A | N/A | N/A | NO | PASS | retained | retained |
| Expected local version guard | N/A | N/A | N/A | N/A | N/A | N/A | N/A | NO | NO | PASS | PASS all participants |
| Atomic two-cell commit | N/A | N/A | N/A | N/A | N/A | N/A | N/A | NO | NO | PASS | retained |
| Atomic bounded frontier commit | N/A | N/A | N/A | N/A | N/A | N/A | N/A | NO | NO | NO | PASS native |
| Participant-order invariance | N/A | N/A | N/A | N/A | N/A | N/A | N/A | NO | NO | PASS native/Rust | PASS native |
| Participant fault rolls back all cells | N/A | N/A | N/A | N/A | N/A | N/A | N/A | NO | NO | PASS native/Rust | PASS native |
| Disjoint frontier commutativity | N/A | N/A | N/A | N/A | N/A | N/A | N/A | NO | NO | pair scope only | PASS native |
| Scoped coordinator IDs, no global tick | N/A | N/A | N/A | N/A | N/A | N/A | N/A | PASS | PASS | PASS audit/test | PASS audit/test |
| Coordinator never selects or queues B/Q/L | N/A | N/A | N/A | N/A | N/A | N/A | N/A | N/A | N/A | PASS audit/test | PASS audit/test |
| Unrelated cells remain unchanged | N/A | N/A | N/A | N/A | N/A | N/A | N/A | N/A | PASS local | PASS pair | PASS frontier |
| Coupled Phase/world crash persistence | NO | NO | NO | NO | NO | NO | NO | NO | NO | NO | NO |
| Wide pair arithmetic | NO | NO | NO | NO | NO | NO | NO | NO | NO | NO | NO |
| Full dual-chart Orthad recurrence | NOT INCLUDED | NOT INCLUDED | NOT INCLUDED | NOT INCLUDED | NOT INCLUDED | NOT YET DERIVED | NOT YET DERIVED | NOT YET DERIVED | NOT YET DERIVED | NOT YET DERIVED | NOT YET DERIVED |
