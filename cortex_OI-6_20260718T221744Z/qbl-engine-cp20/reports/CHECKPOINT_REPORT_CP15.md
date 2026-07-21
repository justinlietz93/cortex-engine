# CP15 checkpoint report

CP15 adds a native and Rust narrow playable streamed-world slice.

The slice performs one atomic actor bootstrap and local QBL/Orthad transition,
emits and registers one exact version-tagged stream request, admits a stable
shell completion without simulation mutation, and requires a second explicit
local cause before atomically activating the zone and moving the actor.

Packaging-host validation:

- GCC optimized CP0–CP15 regressions: PASS;
- GCC AddressSanitizer/UndefinedBehaviorSanitizer/leak checks: PASS;
- GCC static analyzer: PASS;
- Clang optimized CP0–CP15 regressions: PASS;
- streamed-slice authority audit: PASS;
- complete streamed-slice replay: PASS;
- stale completion rejection: PASS;
- activation rollback and retry: PASS;
- duplicate activation idempotence: PASS;
- CP15 benchmark: approximately 50,241 fresh complete slices/second on the
  packaging host, including initialization, bootstrap, effect registration,
  completion admission, and activation.

Cargo is unavailable on the packaging host. Rust target validation remains part
of the target script.
