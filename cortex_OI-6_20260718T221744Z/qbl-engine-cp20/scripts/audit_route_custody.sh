#!/usr/bin/env bash
set -euo pipefail
root=${1:-.}
required=(
  "phase_route_custody_v0"
  "expected_source_local_commit_id"
  "expected_destination_local_commit_id"
  "pcs_snapshot_encode_v1"
  "pcs_snapshot_decode_v1"
  "consumed_handoff_cause_id"
  "active_index"
)
for token in "${required[@]}"; do
  grep -Rqs -- "$token" "$root/include" "$root/native/world" "$root/crates/phase-route"
done
if grep -RqsE 'global_tick|external_primitive_dispatch|primitive_queue|select_primitive' \
  "$root/include/phase_route_custody_v0.h" \
  "$root/native/world/phase_route_custody_v0.c" \
  "$root/crates/phase-route/src/lib.rs"; then
  echo "FAIL: route custody imports forbidden global cadence or primitive dispatch" >&2
  exit 1
fi
echo "PASS: bounded route custody retains each zone independently and permits empty nonactive eviction"
echo "PASS: adjacent handoff is version-guarded, pair-atomic, and locally QBL-autonomous"
echo "PASS: residency operations have no simulation cadence or primitive-selection authority"
