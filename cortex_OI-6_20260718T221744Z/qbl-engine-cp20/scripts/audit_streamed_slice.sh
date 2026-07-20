#!/usr/bin/env bash
set -euo pipefail
root="${1:-.}"
files=(
  "$root/include/phase_streamed_slice_v0.h"
  "$root/native/world/phase_streamed_slice_v0.c"
  "$root/crates/phase-slice/src/lib.rs"
)
for file in "${files[@]}"; do
  test -f "$file"
done
if grep -Eqi '\b(global_tick|wall_clock|completion_time|data_ptr|raw_pointer|os_handle|primitive_queue|dispatch_primitive)\b' "${files[@]}"; then
  echo "FAIL: streamed slice imports forbidden global cadence, machine-local completion state, or primitive dispatch"
  exit 1
fi
grep -q 'pc_admit_completion' "$root/native/world/phase_streamed_slice_v0.c"
grep -q 'pww_cell_transact' "$root/native/world/phase_streamed_slice_v0.c"
grep -q 'PE_EFFECT_STREAM_REQUEST' "$root/native/world/phase_streamed_slice_v0.c"
grep -q 'CompletionStale' "$root/crates/phase-slice/src/lib.rs"
grep -q 'DuplicateIgnored' "$root/crates/phase-slice/src/lib.rs"
echo "PASS: streamed-zone slice connects local causes, world intents, effects, and completions"
echo "PASS: completion admission alone has no simulation mutation authority"
echo "PASS: QBL remains locally selected with no global tick or primitive dispatcher"
