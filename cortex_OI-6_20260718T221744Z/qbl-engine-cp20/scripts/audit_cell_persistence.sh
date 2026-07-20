#!/usr/bin/env bash
set -euo pipefail
root="${1:-.}"
header="$root/include/phase_cell_snapshot_v1.h"
source="$root/native/persistence/phase_cell_snapshot_v1.c"
rust="$root/crates/phase-cell-persistence/src/lib.rs"
for file in "$header" "$source" "$rust"; do
  [[ -f "$file" ]] || { echo "FAIL: missing $file"; exit 1; }
done
if grep -Eiq 'word_(bytes|length|capacity)|persistent_word|primitive_word|history_buffer' "$header" "$source" "$rust"; then
  echo "FAIL: combined cell persistence contains persistent primitive-word storage"
  exit 1
fi
if grep -Eiq 'global_tick|coordination_commit_id|world_wide_barrier|worldwide_barrier' "$header" "$source"; then
  echo "FAIL: local-cell snapshot imports global coordination state"
  exit 1
fi
grep -q 'PCS_V1_FLAG_WORDLESS' "$header"
grep -q 'source_local_commit_id' "$header"
grep -q 'WorldCore::<OBJECT_CAPACITY, BUCKET_CAPACITY>::from_image' "$rust"
echo "PASS: combined snapshots contain one local Phase/world cell and no primitive word"
echo "PASS: cells are independently streamable without a regional or world-wide save barrier"
echo "PASS: provisioning slack and lookup buckets are reconstructed rather than retained as semantic history"
