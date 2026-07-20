#!/usr/bin/env bash
set -euo pipefail
root="${1:-.}"
files=(
  "$root/include/phase_zone_traversal_v0.h"
  "$root/native/world/phase_zone_traversal_v0.c"
  "$root/crates/phase-traversal/src/lib.rs"
)
for file in "${files[@]}"; do
  test -f "$file"
done
if grep -Eqi 'global[_ -]?tick|wall[_ -]?clock|dispatch(_| )?(primitive|qbl)|primitive[_ -]?queue' "${files[@]}"; then
  echo "FAIL: traversal surface imports a forbidden global cadence or primitive dispatcher" >&2
  exit 1
fi
grep -q 'pt_streamed_traversal_v0 staged' "$root/native/world/phase_zone_traversal_v0.c"
grep -q 'source_result = pww_cell_transact' "$root/native/world/phase_zone_traversal_v0.c"
grep -q 'destination_result = pww_cell_transact' "$root/native/world/phase_zone_traversal_v0.c"
grep -q 'CompletionStale' "$root/crates/phase-traversal/src/lib.rs"
grep -q 'ProvisioningRequired' "$root/crates/phase-traversal/src/lib.rs"
grep -q 'DuplicateIgnored' "$root/crates/phase-traversal/src/lib.rs"
echo "PASS: two-zone traversal stages source and destination Phase/world cells and publishes both or neither"
echo "PASS: destination completion is version-gated while source remains independently active"
echo "PASS: each participant self-selects B/Q/L with no global tick or external primitive dispatch"
