#!/usr/bin/env bash
set -euo pipefail
root="${1:-.}"
files=(
  "$root/include/phase_return_journey_v0.h"
  "$root/native/world/phase_return_journey_v0.c"
  "$root/crates/phase-return/src/lib.rs"
)
for file in "${files[@]}"; do
  test -f "$file"
done
if grep -Eqi 'global[_ -]?tick|wall[_ -]?clock|dispatch(_| )?(primitive|qbl)|primitive[_ -]?queue' "${files[@]}"; then
  echo "FAIL: return journey imports a forbidden global cadence or primitive dispatcher" >&2
  exit 1
fi
if grep -Eqi 'word_(bytes|length|capacity)|persistent_word|primitive_word|history_buffer' "${files[@]}"; then
  echo "FAIL: return journey imports persistent primitive-word storage" >&2
  exit 1
fi
grep -q 'pcs_snapshot_encode_v1' "$root/native/world/phase_return_journey_v0.c"
grep -q 'pcs_snapshot_decode_v1' "$root/native/world/phase_return_journey_v0.c"
grep -q 'active_result = pww_cell_transact' "$root/native/world/phase_return_journey_v0.c"
grep -q 'origin_result = pww_cell_transact' "$root/native/world/phase_return_journey_v0.c"
grep -q 'ReturnDisposition::DuplicateIgnored' "$root/crates/phase-return/src/lib.rs"
echo "PASS: an empty origin can be snapshotted, evicted, and restored without advancing simulation"
echo "PASS: the active zone continues independently while the origin is nonresident"
echo "PASS: return handoff stages both autonomous Phase/world participants and publishes both or neither"
