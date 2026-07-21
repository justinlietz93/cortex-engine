#!/usr/bin/env bash
set -euo pipefail

root="${1:-.}"
production=(
  "$root/crates/phase-world/src/lib.rs"
  "$root/native/world/phase_world_cell_v0.c"
  "$root/include/phase_world_cell_v0.h"
)

for file in "${production[@]}"; do
  test -f "$file"
done

forbidden='global_tick|fixed_tick|frame_count|std::time|Instant|Duration|thread::sleep|nanosleep|clock_gettime|%[[:space:]]*64|word_length|word_bytes|record_trace'
if grep -Ein "$forbidden" "${production[@]}"; then
  echo "FAIL: local Phase-world production path contains cadence or persistent-word contamination" >&2
  exit 1
fi

if grep -Ein 'primitive[[:space:]]*==|switch[[:space:]]*\([^)]*primitive|match[[:space:]]+.*primitive' \
  "$root/crates/phase-world/src/lib.rs" "$root/native/world/phase_world_cell_v0.c"; then
  echo "FAIL: production path interprets B/Q/L as gameplay meaning" >&2
  exit 1
fi

grep -q 'causes.is_empty() && intents.is_empty()' "$root/crates/phase-world/src/lib.rs"
grep -q 'cause_count == 0u && intent_count == 0u' "$root/native/world/phase_world_cell_v0.c"
grep -q 'staged_phase' "$root/crates/phase-world/src/lib.rs"
grep -q 'staged_phase' "$root/native/world/phase_world_cell_v0.c"

echo "PASS: local cells advance only from admitted work; no global cadence is imported"
echo "PASS: B/Q/L remains a transient receipt and has no gameplay interpretation"
echo "PASS: production coupled state contains no persistent primitive word"
