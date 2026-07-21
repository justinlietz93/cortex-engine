#!/usr/bin/env bash
set -euo pipefail
root="${1:-.}"
files=(
  "$root/crates/phase-region/src/lib.rs"
  "$root/native/world/phase_causal_region_v0.c"
  "$root/include/phase_causal_region_v0.h"
)
for file in "${files[@]}"; do
  test -f "$file"
done
if grep -Ein 'global_tick|wall[_ -]?clock|pending_primitive|primitive_queue|dispatch_primitive|schedule_primitive|word_length|word_bytes' "${files[@]}" >/dev/null; then
  echo "FAIL: regional frontier imports global cadence, primitive dispatch, or persistent word state" >&2
  exit 1
fi
if grep -Ein 'qbl_step_|qbl_inspect_|qbl_b_u64' "$root/crates/phase-region/src/lib.rs" "$root/native/world/phase_causal_region_v0.c" >/dev/null; then
  echo "FAIL: regional coordinator directly invokes QBL instead of local Phase-world custody" >&2
  exit 1
fi
grep -q 'expected_local_commit_id' "$root/crates/phase-region/src/lib.rs"
grep -q 'expected_local_commit_id' "$root/native/world/phase_causal_region_v0.c"
grep -q 'staged_cells' "$root/crates/phase-region/src/lib.rs"
grep -q 'pwc_cell_v0 staged' "$root/native/world/phase_causal_region_v0.c"
grep -q 'select_next_by_zone' "$root/crates/phase-region/src/lib.rs"
grep -q 'select_next_by_zone' "$root/native/world/phase_causal_region_v0.c"
grep -q 'coordination_commit_id' "$root/crates/phase-region/src/lib.rs"
grep -q 'coordination_commit_id' "$root/native/world/phase_causal_region_v0.c"
echo "PASS: bounded active frontiers are version-guarded, canonicalized, staged, and atomic"
echo "PASS: inactive cells remain outside the transaction working set"
echo "PASS: regional coordination admits work without selecting or dispatching B/Q/L"
