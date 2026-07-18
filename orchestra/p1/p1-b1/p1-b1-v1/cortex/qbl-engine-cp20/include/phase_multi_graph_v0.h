#ifndef PHASE_MULTI_GRAPH_V0_H
#define PHASE_MULTI_GRAPH_V0_H

#include <stddef.h>
#include <stdint.h>

#include "phase_cell_snapshot_v1.h"
#include "phase_wide_v0.h"

#define PMG_MAX_NODES 5u
#define PMG_MAX_EDGES 8u
#define PMG_MAX_TRAVELERS 4u
#define PMG_MAX_REQUESTS 8u
#define PMG_EDGE_NONE UINT32_MAX
#define PMG_NODE_NONE UINT32_MAX
#define PMG_TRAVELER_NONE UINT32_MAX

#define PMG_STATUS_OK 0u
#define PMG_STATUS_INVALID_ARGUMENT 1u
#define PMG_STATUS_TRAVELER_EXISTS 2u
#define PMG_STATUS_TRAVELER_NOT_FOUND 3u
#define PMG_STATUS_TRAVELER_LIMIT 4u
#define PMG_STATUS_NODE_RANGE 5u
#define PMG_STATUS_NODE_NOT_RESIDENT 6u
#define PMG_STATUS_NODE_ALREADY_RESIDENT 7u
#define PMG_STATUS_NODE_NOT_EMPTY 8u
#define PMG_STATUS_EDGE_NOT_FOUND 9u
#define PMG_STATUS_STALE_VERSION 10u
#define PMG_STATUS_CLAIMS_PENDING 11u
#define PMG_STATUS_NO_CLAIM 12u
#define PMG_STATUS_EDGE_CONFLICT_LOST 13u
#define PMG_STATUS_NODE_CONFLICT_LOST 14u
#define PMG_STATUS_PROVISION_REQUIRED 15u
#define PMG_STATUS_SOURCE_PHASE_FAILURE 16u
#define PMG_STATUS_DESTINATION_PHASE_FAILURE 17u
#define PMG_STATUS_SOURCE_WORLD_FAILURE 18u
#define PMG_STATUS_DESTINATION_WORLD_FAILURE 19u
#define PMG_STATUS_ACTOR_MISSING 20u
#define PMG_STATUS_DESTINATION_SPAWN_REJECTED 21u
#define PMG_STATUS_COMMIT_EXHAUSTED 22u
#define PMG_STATUS_DUPLICATE_IGNORED 23u
#define PMG_STATUS_GRAPH_DISCONNECTED 24u
#define PMG_STATUS_DUPLICATE_EDGE 25u
#define PMG_STATUS_DUPLICATE_REQUEST 26u
#define PMG_STATUS_SNAPSHOT_FAILURE 27u
#define PMG_STATUS_SNAPSHOT_MISMATCH 28u

#define PMG_PARTICIPANT_NONE 0u
#define PMG_PARTICIPANT_SOURCE 1u
#define PMG_PARTICIPANT_DESTINATION 2u

typedef struct pmg_edge_v0 {
    uint32_t node_a;
    uint32_t node_b;
    uint64_t edge_key;
} pmg_edge_v0;

typedef struct pmg_node_v0 {
    pww_cell_v0 cell;
    uint8_t snapshot[PCS_V1_MAX_SIZE];
    pcs_receipt_v1 snapshot_receipt;
    uint64_t snapshot_bytes;
    uint64_t zone_key;
    uint32_t occupant_mask;
    uint8_t resident;
    uint8_t retained;
    uint16_t reserved0;
} pmg_node_v0;

typedef struct pmg_traveler_v0 {
    uint64_t traveler_key;
    uint64_t actor_key;
    uint64_t consumed_handoff_cause_id;
    uint64_t claim_set_id;
    uint64_t claim_request_key;
    uint64_t claim_handoff_cause_id;
    uint64_t expected_source_local_commit_id;
    uint64_t expected_destination_local_commit_id;
    uint32_t current_node;
    uint32_t claim_edge_index;
    uint32_t claim_destination_node;
    uint32_t source_sequence;
    uint32_t destination_sequence;
    uint8_t active;
    uint8_t claim_active;
    uint16_t reserved0;
} pmg_traveler_v0;

typedef struct pmg_graph_v0 {
    pmg_node_v0 nodes[PMG_MAX_NODES];
    pmg_edge_v0 edges[PMG_MAX_EDGES];
    pmg_traveler_v0 travelers[PMG_MAX_TRAVELERS];
    uint64_t node_claim_owner[PMG_MAX_NODES];
    uint64_t edge_claim_owner[PMG_MAX_EDGES];
    uint64_t graph_key;
    uint64_t graph_commit_id;
    uint64_t active_claim_set_id;
    uint32_t node_count;
    uint32_t edge_count;
    uint32_t traveler_count;
    uint32_t claims_pending;
} pmg_graph_v0;

typedef struct pmg_request_v0 {
    uint64_t request_key;
    uint64_t traveler_key;
    uint64_t handoff_cause_id;
    uint64_t expected_source_local_commit_id;
    uint64_t expected_destination_local_commit_id;
    uint32_t destination_node;
    uint32_t source_sequence;
    uint32_t destination_sequence;
    uint32_t reserved0;
} pmg_request_v0;

typedef struct pmg_claim_result_v0 {
    uint32_t status;
    uint32_t source_node;
    uint32_t destination_node;
    uint32_t edge_index;
    uint64_t edge_key;
    uint64_t request_key;
    uint64_t traveler_key;
    uint64_t claim_set_id;
} pmg_claim_result_v0;

typedef struct pmg_receipt_v0 {
    uint32_t status;
    uint32_t source_primitive;
    uint32_t destination_primitive;
    uint32_t required_pair_limbs;
    uint32_t fault_participant;
    uint32_t traveler_index;
    uint32_t source_node;
    uint32_t destination_node;
    uint32_t edge_index;
    uint32_t claims_pending;
    uint64_t edge_key;
    uint64_t graph_commit_id;
    uint64_t claim_set_id;
    uint64_t request_key;
    uint64_t traveler_key;
    uint64_t actor_key;
    uint64_t source_local_commit_id;
    uint64_t destination_local_commit_id;
    uint64_t source_phase_fingerprint;
    uint64_t source_world_fingerprint;
    uint64_t destination_phase_fingerprint;
    uint64_t destination_world_fingerprint;
} pmg_receipt_v0;

uint32_t pmg_graph_init(pmg_graph_v0 *graph,
                        uint64_t graph_key,
                        const uint64_t *zone_keys,
                        size_t node_count,
                        const uint32_t *edge_pairs,
                        size_t edge_count,
                        uint32_t pair_limb_limit);

uint32_t pmg_find_edge(const pmg_graph_v0 *graph, uint32_t left, uint32_t right);
uint32_t pmg_find_traveler(const pmg_graph_v0 *graph, uint64_t traveler_key);

pmg_receipt_v0 pmg_bootstrap_traveler(pmg_graph_v0 *graph,
                                      uint64_t traveler_key,
                                      uint32_t node_index,
                                      uint64_t bootstrap_cause_id,
                                      uint32_t source_sequence,
                                      uint16_t actor_health);

pmg_receipt_v0 pmg_advance_node(pmg_graph_v0 *graph,
                                uint32_t node_index,
                                uint32_t source_sequence,
                                uint64_t payload0,
                                uint64_t payload1);

uint32_t pmg_admit_claims(pmg_graph_v0 *graph,
                          uint64_t claim_set_id,
                          const pmg_request_v0 *requests,
                          size_t request_count,
                          pmg_claim_result_v0 *results,
                          size_t result_capacity);

pmg_receipt_v0 pmg_publish_claim(pmg_graph_v0 *graph, uint64_t traveler_key);

pmg_receipt_v0 pmg_evict_node(pmg_graph_v0 *graph, uint32_t node_index);
pmg_receipt_v0 pmg_restore_node(pmg_graph_v0 *graph, uint32_t node_index);

uint32_t pmg_provision_node_pair_limbs(pmg_graph_v0 *graph,
                                       uint32_t node_index,
                                       uint32_t new_limit);

uint64_t pmg_graph_fingerprint(const pmg_graph_v0 *graph);

#endif
