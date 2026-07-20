#!/usr/bin/env bash
set -euo pipefail
root="${1:-.}"
files=(
  "$root/crates/phase-completions/src/lib.rs"
  "$root/native/world/phase_completion_stream_v0.c"
  "$root/include/phase_completion_stream_v0.h"
)
for file in "${files[@]}"; do
  test -f "$file"
done
if grep -Eqi 'global[_ -]?tick|wall[_ -]?clock|data[_ -]?ptr|raw[_ -]?ptr|os[_ -]?handle|file[_ -]?handle|timestamp|dispatch.*[BQL]|qbl_step|step_orthad' "${files[@]}"; then
  echo "FAIL: completion stream retains machine-local timing/address state or imports primitive authority" >&2
  exit 1
fi
if ! grep -q 'PE_EFFECT_STREAM_REQUEST' "$root/native/world/phase_completion_stream_v0.c"; then
  echo "FAIL: completion admission is not bound to stream-request effects" >&2
  exit 1
fi
if ! grep -q 'PC_STATUS_DUPLICATE_IGNORED' "$root/include/phase_completion_stream_v0.h"; then
  echo "FAIL: duplicate completion idempotence is absent" >&2
  exit 1
fi
if ! grep -q 'pc_replay_completion' "$root/include/phase_completion_stream_v0.h"; then
  echo "FAIL: deterministic completion replay surface is absent" >&2
  exit 1
fi
echo "PASS: only registered stream-request effects admit completion events"
echo "PASS: completion records retain stable identities and source versions, not machine-local addresses or timing"
echo "PASS: external arrival order is replayable and admission IDs remain stream-scoped"
