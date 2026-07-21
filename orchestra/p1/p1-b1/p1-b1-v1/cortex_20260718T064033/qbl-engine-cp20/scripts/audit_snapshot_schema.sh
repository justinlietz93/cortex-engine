#!/usr/bin/env bash
set -euo pipefail

files=(
  native/persistence/qbl_snapshot.c
  crates/qbl-persistence/src/lib.rs
)

forbidden='word_bytes|word_length|word_capacity|step_count|transition_count|primitive_history|recorded_word'
if grep -En "$forbidden" "${files[@]}"; then
  echo "FAIL: word/history field entered the authoritative snapshot schema" >&2
  exit 1
fi

grep -q 'QBL_SNAPSHOT_MAGIC' native/persistence/qbl_snapshot.c
grep -q 'QBL_SNAPSHOT_HEADER_SIZE' native/persistence/qbl_snapshot.c
grep -q 'QBL_SNAPSHOT_CHECKSUM_OFFSET' native/persistence/qbl_snapshot.c
grep -q 'QBL_SNAPSHOT_MAGIC' crates/qbl-persistence/src/lib.rs

echo "PASS: snapshot schema contains custody + retained Orthad only"
echo "forbidden persistent history fields: absent"
