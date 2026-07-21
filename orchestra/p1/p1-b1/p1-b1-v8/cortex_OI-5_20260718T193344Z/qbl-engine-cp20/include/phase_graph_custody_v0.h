#ifndef PHASE_GRAPH_CUSTODY_V0_H
#define PHASE_GRAPH_CUSTODY_V0_H

#include <stddef.h>
#include <stdint.h>

#include "phase_cell_snapshot_v1.h"
#include "phase_wide_v0.h"

#define PGG_GRAPH_MAX_NODES 5u
#define PGG_GRAPH_MAX_EDGES 8u
#define PGG_EDGE_NONE UINT32_MAX

#define PGG_STATUS_OK 0u
#define PGG_STATUS_INVALID_ARGUMENT 1u
#define PGG_STATUS_ALREADY_BOOTSTRAPPED 2u
#define PGG_STATUS_NOT_BOOTSTRAPPED 3u
#define PGG_STATUS_NODE_RANGE 4u
#define PGG_STATUS_NODE_NOT_RESIDENT 5u
#define PGG_STATUS_NODE_ALREADY_RESIDENT 6u
#define PGG_STATUS_NODE_NOT_EMPTY 7u
#define PGG_STATUS_ACTIVE_NODE 8u
#define PGG_STATUS_EDGE_NOT_FOUND 9u
#define PGG_STATUS_ACTOR_MISSING 10u
#define PGG_STATUS_STALE_VERSION 11u
#define PGG_STATUS_PROVISION_REQUIRED 12u
#define PGG_STATUS_SOURCE_PHASE_FAILURE 13u
#define PGG_STATUS_DESTINATION_PHASE_FAILURE 14u
#define PGG_STATUS_SOURCE_WORLD_FAILURE 15u
#define PGG_STATUS_DESTINATION_WORLD_FAILURE 16u
#define PGG_STATUS_DESTINATION_SPAWN_REJECTED 17u
#define PGG_STATUS_SNAPSHOT_FAILURE 18u
#define PGG_STATUS_SNAPSHOT_MISMATCH 19u
#define PGG_STATUS_COMMIT_EXHAUSTED 20u
#define PGG_STATUS_DUPLICATE_IGNORED 21u
#define PGG_STATUS_GRAPH_DISCONNECTED 22u
#define PGG_STATUS_DUPLICATE_EDGE 23u

#define PGG_PARTICIPANT_NONE 0u
#define PGG_PARTICIPANT_SOURCE 1u
#define PGG_PARTICIPANT_DESTINATION 2u

typedef struct pgg_edge_v0 {
    uint32_t node_a;
    uint32_t node_b;
    uint64_t edge_key;
} pgg_edge_v0;

typedef struct pgg_node_v0 {
    pww_cell_v0 cell;
    uint8_t snapshot[PCS_V1_MAX_SIZE];
    pcs_receipt_v1 snapshot_receipt;
    uint64_t snapshot_bytes;
    uint64_t zone_key;
    uint8_t resident;
    uint8_t retained;
    uint16_t reserved0;
    uint32_t reserved1;
} pgg_node_v0;

typedef struct pgg_graph_v0 {
    pgg_node_v0 nodes[PGG_GRAPH_MAX_NODES];
    pgg_edge_v0 edges[PGG_GRAPH_MAX_EDGES];
    uint64_t graph_key;
    uint64_t traveler_key;
    uint64_t actor_key;
    uint64_t graph_commit_id;
    uint64_t consumed_handoff_cause_id;
    uint32_t node_count;
    uint32_t edge_count;
    uint32_t active_index;
    uint8_t bootstrapped;
    uint8_t reserved0[3];
} pgg_graph_v0;

typedef struct pgg_receipt_v0 {
    uint32_t status;
    uint32_t source_primitive;
    uint32_t destination_primitive;
    uint32_t required_pair_limbs;
    uint32_t fault_participant;
    uint32_t source_index;
    uint32_t destination_index;
    uint32_t active_index;
    uint32_t edge_index;
    uint32_t reserved0;
    uint64_t edge_key;
    uint64_t graph_commit_id;
    uint64_t source_local_commit_id;
    uint64_t destination_local_commit_id;
    uint64_t traveler_key;
    uint64_t actor_key;
    uint64_t snapshot_bytes;
    uint64_t source_phase_fingerprint;
    uint64_t source_world_fingerprint;
    uint64_t destination_phase_fingerprint;
    uint64_t destination_world_fingerprint;
} pgg_receipt_v0;

uint32_t pgg_graph_init(pgg_graph_v0 *graph,
                        uint64_t graph_key,
                        uint64_t traveler_key,
                        const uint64_t *zone_keys,
                        size_t node_count,
                        const uint32_t *edge_pairs,
                        size_t edge_count,
                        uint32_t pair_limb_limit);

uint32_t pgg_find_edge(const pgg_graph_v0 *graph,
                       uint32_t left,
                       uint32_t right);

pgg_receipt_v0 pgg_bootstrap(pgg_graph_v0 *graph,
                             uint64_t bootstrap_cause_id,
                             uint32_t source_sequence,
                             uint16_t actor_health);

pgg_receipt_v0 pgg_advance_active(pgg_graph_v0 *graph,
                                  uint32_t source_sequence,
                                  uint64_t payload0,
                                  uint64_t payload1);

pgg_receipt_v0 pgg_evict_node(pgg_graph_v0 *graph, uint32_t node_index);
pgg_receipt_v0 pgg_restore_node(pgg_graph_v0 *graph, uint32_t node_index);

uint32_t pgg_provision_node_pair_limbs(pgg_graph_v0 *graph,
                                       uint32_t node_index,
                                       uint32_t new_limit);

pgg_receipt_v0 pgg_handoff(pgg_graph_v0 *graph,
                           uint64_t handoff_cause_id,
                           uint32_t destination_index,
                           uint64_t expected_source_local_commit_id,
                           uint64_t expected_destination_local_commit_id,
                           uint32_t source_sequence,
                           uint32_t destination_sequence);

uint64_t pgg_graph_fingerprint(const pgg_graph_v0 *graph);

#endif
