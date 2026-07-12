# Acceptance matrix

| Requirement | CP0 | CP1 | CP2 | CP3 | CP4 | CP5 |
|---|---:|---:|---:|---:|---:|---:|
| Zero third-party Rust dependencies | PASS | PASS | PASS | PASS | PASS | PASS by manifests |
| Assembly has no undefined symbols or syscalls | PASS | PASS | PASS | PASS | PASS | PASS |
| ABI agreement | PASS | PASS | PASS | PASS | PASS | PASS |
| Exact autonomous `B > Q > L` | N/A | N/A | PASS | PASS | retained | retained |
| Atomic primitive mutation | N/A | N/A | N/A | PASS | retained | retained |
| Exact finite-prefix trace | N/A | N/A | N/A | observational | PASS | optional oracle |
| Flat word required by live state | N/A | N/A | N/A | NO | YES in CP4 path | NO |
| Primitive discarded after tick | N/A | N/A | N/A | receipt exists | NO | PASS |
| Recovered `B` active-axis mutation | N/A | N/A | N/A | N/A | N/A | PASS |
| Recovered `Q` phase mutation | N/A | N/A | N/A | N/A | N/A | PASS |
| Recovered `L` latch/extend | N/A | N/A | N/A | N/A | N/A | PASS |
| First completed axis `i/4895` | N/A | N/A | N/A | N/A | N/A | PASS |
| Trace tamper cannot alter evolution | N/A | N/A | N/A | N/A | N/A | PASS |
| Wordless snapshot continuation | N/A | N/A | N/A | N/A | N/A | PASS |
| Assembly/reference local-Orthad differential | N/A | N/A | N/A | N/A | N/A | PASS, 55,800 states |
| Failure atomicity | partial | partial | partial | PASS | PASS | PASS |
| No special transition at 64 | N/A | N/A | semantic lock | PASS | PASS | PASS |
| Full dual-chart Orthad recurrence | NOT INCLUDED | NOT INCLUDED | NOT INCLUDED | NOT INCLUDED | NOT INCLUDED | NOT YET DERIVED |
| Durable persistence | NOT INCLUDED | NOT INCLUDED | NOT INCLUDED | NOT INCLUDED | NOT INCLUDED | CP6 |
