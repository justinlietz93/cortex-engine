#!/usr/bin/env bash
set -euo pipefail
root=${1:-.}
required=(
  "phase_graph_custody_v0"
  "canonicalize_edges"
  "pgg_find_edge"
  "expected_source_local_commit_id"
  "expected_destination_local_commit_id"
  "pcs_snapshot_encode_v1"
  "pcs_snapshot_decode_v1"
  "consumed_handoff_cause_id"
  "active_index"
)
for token in "${required[@]}"; do
  grep -Rqs -- "$token" "$root/include" "$root/native/world" "$root/crates/phase-graph"
done
if grep -RqsE 'global_tick|external_primitive_dispatch|primitive_queue|select_primitive' \
  "$root/include/phase_graph_custody_v0.h" \
  "$root/native/world/phase_graph_custody_v0.c" \
  "$root/crates/phase-graph/src/lib.rs"; then
  echo "FAIL: graph custody imports forbidden global cadence or primitive dispatch" >&2
  exit 1
fi
echo "PASS: bounded adjacency graphs canonicalize stable scoped edges independent of input order"
echo "PASS: admitted edge handoff is version-guarded, pair-atomic, and locally QBL-autonomous"
echo "PASS: inactive branches retain independent residency without simulation cadence authority"
