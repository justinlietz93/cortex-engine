# CP19 checkpoint report

## Result

PASS on the packaging host for native C11/GNU assembly regressions, graph audit,
GCC address/undefined sanitizers, GCC static analysis, benchmark construction,
Clang optimized validation, manifest verification, and fresh-archive native
revalidation.

The CP19 graph benchmark completed at 43,181 ns per two-handoff branch on the packaging host (23,159 complete branches/s).

Rust sources and tests are included. The packaging host does not provide a Rust
toolchain, so `cargo test --workspace` remains a target-machine acceptance step.

## Closed surface

- five-node branching fixture with canonical edges `(0,1)`, `(0,2)`, `(1,3)`,
  and `(2,4)`;
- deterministic edge identity independent of input pair order and orientation;
- explicit branch handoffs `0 -> 2 -> 4` while the unused branch is nonresident;
- missing-edge and stale-version rejection before pair mutation;
- inactive-node fingerprint isolation;
- exact wordless snapshot eviction and restoration;
- transition-155 provisioning rollback and same-cause retry;
- duplicate handoff idempotence;
- byte/state-equal deterministic replay.

## Mathematical boundary

The graph composes the recovered local active-axis Orthad kernel. The full lifted
object, primary pairing, opposed-chart matrices, and directed-transfer recurrences
are now complete and ready for exact post-CP20 integration. CP19 remains a
historical pre-integration checkpoint.
