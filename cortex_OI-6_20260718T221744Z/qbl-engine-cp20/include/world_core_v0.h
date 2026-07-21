#ifndef WORLD_CORE_V0_H
#define WORLD_CORE_V0_H

#include <stddef.h>
#include <stdint.h>

#define WC_CP7_OBJECT_CAPACITY 8u
#define WC_CP7_CAUSE_CAPACITY 16u
#define WC_CP7_INTENT_CAPACITY 64u
#define WC_NON_SPATIAL_SITE UINT16_MAX

#define WC_CAUSE_EXTERNAL_INPUT 1u

#define WC_INTENT_DESPAWN_OBJECT 0u
#define WC_INTENT_SPAWN_OBJECT 2u
#define WC_INTENT_REPLACE_KINEMATICS 3u
#define WC_INTENT_APPLY_HEALTH_DELTA 6u

#define WC_REDUCER_LIFECYCLE 0u
#define WC_REDUCER_EXCLUSIVE 1u
#define WC_REDUCER_ADDITIVE 2u

#define WC_KIND_ACTOR 1u
#define WC_KIND_ITEM 2u

#define WC_STATUS_OK 0u
#define WC_STATUS_NO_WORK 1u
#define WC_STATUS_FAULT 2u

#define WC_FAULT_NONE 0u
#define WC_FAULT_CAUSE_MISSING 1u
#define WC_FAULT_CAUSE_CAPACITY 2u
#define WC_FAULT_INTENT_CAPACITY 3u
#define WC_FAULT_INVALID_CAUSE 4u
#define WC_FAULT_DUPLICATE_CAUSE 5u
#define WC_FAULT_INVALID_INTENT 6u
#define WC_FAULT_DUPLICATE_INTENT 7u
#define WC_FAULT_OBJECT_NOT_FOUND 8u
#define WC_FAULT_DUPLICATE_LIFECYCLE 9u
#define WC_FAULT_LIFECYCLE_WRITE_CONFLICT 10u
#define WC_FAULT_EXCLUSIVE_CONFLICT 11u
#define WC_FAULT_WIDE_OVERFLOW 12u
#define WC_FAULT_KEY_EXHAUSTED 13u
#define WC_FAULT_TRANSITION_EXHAUSTED 14u

#define WC_XI_NOT_DERIVED 1u

typedef struct wc_cause_v0 {
    uint8_t lane_rank;
    uint8_t subsystem_rank;
    uint16_t kind;
    uint32_t source_sequence;
    uint64_t source_zone;
    uint64_t source_object;
    uint64_t payload0;
    uint64_t payload1;
} wc_cause_v0;

typedef struct wc_intent_v0 {
    uint8_t lane_rank;
    uint8_t subsystem_rank;
    uint16_t kind;
    uint32_t flags;
    uint64_t source_zone;
    uint64_t source_object;
    uint32_t source_sequence;
    uint16_t target_field;
    uint8_t reducer;
    uint8_t reserved;
    uint64_t target;
    uint64_t aux;
    uint64_t value0;
    uint64_t value1;
} wc_intent_v0;

typedef struct wc_handle_v0 {
    uint32_t slot;
    uint32_t generation;
} wc_handle_v0;

typedef struct wc_world_v0 {
    uint64_t accepted_transition_id;
    uint64_t next_object_key;
    uint64_t zone_key;
    uint32_t object_count;
    uint8_t alive[WC_CP7_OBJECT_CAPACITY];
    uint32_t generation[WC_CP7_OBJECT_CAPACITY];
    uint64_t object_key[WC_CP7_OBJECT_CAPACITY];
    uint16_t kind[WC_CP7_OBJECT_CAPACITY];
    uint16_t flags[WC_CP7_OBJECT_CAPACITY];
    uint16_t surface_site[WC_CP7_OBJECT_CAPACITY];
    uint32_t next_in_site[WC_CP7_OBJECT_CAPACITY];
    int32_t pos_x[WC_CP7_OBJECT_CAPACITY];
    int32_t pos_y[WC_CP7_OBJECT_CAPACITY];
    int32_t pos_z[WC_CP7_OBJECT_CAPACITY];
    int32_t vel_x[WC_CP7_OBJECT_CAPACITY];
    int32_t vel_y[WC_CP7_OBJECT_CAPACITY];
    int32_t vel_z[WC_CP7_OBJECT_CAPACITY];
    uint16_t orientation[WC_CP7_OBJECT_CAPACITY];
    uint16_t actor_health[WC_CP7_OBJECT_CAPACITY];
    uint16_t item_type[WC_CP7_OBJECT_CAPACITY];
    uint16_t item_stack[WC_CP7_OBJECT_CAPACITY];
} wc_world_v0;

typedef struct wc_transition_result_v0 {
    uint32_t status;
    uint32_t fault;
    uint32_t accepted_intents;
    uint32_t rejected_requests;
    uint64_t transition_id;
    uint64_t fingerprint;
} wc_transition_result_v0;

void wc_world_init(wc_world_v0 *world, uint64_t zone_key);
wc_cause_v0 wc_external_input(uint32_t source_sequence, uint64_t payload0, uint64_t payload1);
wc_intent_v0 wc_spawn_actor(uint32_t source_sequence, uint16_t health, uint16_t site);
wc_intent_v0 wc_spawn_item(uint32_t source_sequence, uint16_t item_type, uint16_t stack, uint16_t site);
wc_intent_v0 wc_despawn(uint32_t source_sequence, uint64_t target);
wc_intent_v0 wc_replace_kinematics(uint32_t source_sequence, uint64_t target,
                                    int32_t px, int32_t py, int32_t pz,
                                    int32_t vx, int32_t vy, int32_t vz);
wc_intent_v0 wc_apply_health_delta(uint32_t source_sequence, uint64_t target, int64_t delta);
wc_transition_result_v0 wc_world_transact(wc_world_v0 *world,
                                          const wc_cause_v0 *causes, size_t cause_count,
                                          const wc_intent_v0 *intents, size_t intent_count);
uint64_t wc_world_fingerprint(const wc_world_v0 *world);
int wc_world_resolve(const wc_world_v0 *world, uint64_t key);
wc_handle_v0 wc_world_handle(const wc_world_v0 *world, uint64_t key);
int wc_world_validate_handle(const wc_world_v0 *world, wc_handle_v0 handle, uint64_t *key_out);
uint32_t wc_xi_port_status(void);

#endif
