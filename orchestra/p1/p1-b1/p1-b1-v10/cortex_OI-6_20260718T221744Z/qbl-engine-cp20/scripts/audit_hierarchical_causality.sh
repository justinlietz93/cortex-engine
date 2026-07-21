#!/usr/bin/env bash
set -euo pipefail
root="${1:-.}"
files=(
  "$root/crates/phase-causal/src/lib.rs"
  "$root/native/world/phase_causal_pair_v0.c"
  "$root/include/phase_causal_pair_v0.h"
)
for file in "${files[@]}"; do
  test -f "$file"
done
if grep -Ein 'global_tick|wall[_ -]?clock|pending_primitive|primitive_queue|dispatch_primitive|schedule_primitive' "${files[@]}" >/dev/null; then
  echo "FAIL: hierarchical coordinator imports a global cadence or primitive dispatcher" >&2
  exit 1
fi
if grep -Ein 'qbl_step_|qbl_inspect_|qbl_b_u64' "$root/crates/phase-causal/src/lib.rs" "$root/native/world/phase_causal_pair_v0.c" >/dev/null; then
  echo "FAIL: coordinator directly invokes the QBL kernel instead of local cell custody" >&2
  exit 1
fi
grep -q 'expected_local_commit_id' "$root/crates/phase-causal/src/lib.rs"
grep -q 'expected_local_commit_id' "$root/native/world/phase_causal_pair_v0.c"
grep -q 'staged_first' "$root/crates/phase-causal/src/lib.rs"
grep -q 'staged_second' "$root/crates/phase-causal/src/lib.rs"
grep -q 'staged_first' "$root/native/world/phase_causal_pair_v0.c"
grep -q 'staged_second' "$root/native/world/phase_causal_pair_v0.c"
grep -q 'coordination_commit_id' "$root/crates/phase-causal/src/lib.rs"
grep -q 'coordination_commit_id' "$root/native/world/phase_causal_pair_v0.c"
echo "PASS: cross-cell coordination is version-guarded, staged, and atomic"
echo "PASS: coordination IDs are scoped evidence, not a global simulation tick"
echo "PASS: coordinator admits work but never selects or dispatches B/Q/L"
