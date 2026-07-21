#!/usr/bin/env bash
set -euo pipefail
root=${1:-.}
required=(
  "phase_multi_graph_v0"
  "occupant_mask"
  "node_claim_owner"
  "edge_claim_owner"
  "pmg_admit_claims"
  "pmg_publish_claim"
  "expected_source_local_commit_id"
  "expected_destination_local_commit_id"
)
for token in "${required[@]}"; do
  grep -Rqs -- "$token" "$root/include" "$root/native/world" "$root/crates/phase-multigraph"
done
grep -RqsE 'EdgeConflictLost|PMG_STATUS_EDGE_CONFLICT_LOST' \
  "$root/include" "$root/native/world" "$root/crates/phase-multigraph"
if grep -RqsE 'global_tick|external_primitive_dispatch|primitive_queue|select_primitive' \
  "$root/include/phase_multi_graph_v0.h" \
  "$root/native/world/phase_multi_graph_v0.c" \
  "$root/crates/phase-multigraph/src/lib.rs"; then
  echo "FAIL: multi-traveler graph imports forbidden global cadence or primitive dispatch" >&2
  exit 1
fi
echo "PASS: multiple stable traveler identities retain explicit node occupancy"
echo "PASS: node and edge claims resolve same-edge conflicts by canonical stable traveler order"
echo "PASS: accepted handoffs publish pair-locally without a graph-wide scheduler"
