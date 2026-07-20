#ifndef QBL_WIDE_V0_H
#define QBL_WIDE_V0_H

#include <stddef.h>
#include <stdint.h>

#define QBL_WIDE_MAX_PAIR_LIMBS 4u
#define QBL_WIDE_MAX_PRODUCT_LIMBS 8u

#define QBL_WIDE_STATUS_OK 0u
#define QBL_WIDE_STATUS_NULL 1u
#define QBL_WIDE_STATUS_INVALID_PAIR 2u
#define QBL_WIDE_STATUS_OVERFLOW 3u
#define QBL_WIDE_STATUS_INVALID_STATE 4u
#define QBL_WIDE_STATUS_DOMAIN_RANGE 5u
#define QBL_WIDE_STATUS_NEEDS_MORE_LIMBS 16u
#define QBL_WIDE_STATUS_WIDE_EXHAUSTED 17u

#define QBL_WIDE_PRIMITIVE_NONE 0u
#define QBL_WIDE_PRIMITIVE_B 1u
#define QBL_WIDE_PRIMITIVE_Q 2u
#define QBL_WIDE_PRIMITIVE_L 3u

#define QBL_WIDE_REASON_NONE 0u
#define QBL_WIDE_REASON_B_NEXT_WITHIN_CAPACITY 1u
#define QBL_WIDE_REASON_B_FINAL_CROSSING 2u
#define QBL_WIDE_REASON_Q_B_BLOCKED_POSITION_AVAILABLE 3u
#define QBL_WIDE_REASON_L_DOMAIN_SATURATED 4u

typedef struct qbl_wide_custody_v0 {
    uint64_t u[QBL_WIDE_MAX_PAIR_LIMBS];
    uint64_t v[QBL_WIDE_MAX_PAIR_LIMBS];
    uint64_t domain;
    uint64_t local_position;
    uint64_t quarter_turns;
} qbl_wide_custody_v0;

typedef struct qbl_wide_transition_v0 {
    uint32_t primitive;
    uint32_t reason;
    uint32_t state_changed;
    uint32_t reserved;
    uint32_t before_pair_limbs;
    uint32_t after_pair_limbs;
    uint32_t before_product_limbs;
    uint32_t after_product_limbs;
    uint64_t before_phase_positions;
    uint64_t before_global_position;
    uint64_t before_capacity_exponent;
    uint64_t after_phase_positions;
    uint64_t after_global_position;
    uint64_t after_capacity_exponent;
    uint64_t before_product[QBL_WIDE_MAX_PRODUCT_LIMBS];
    uint64_t after_product[QBL_WIDE_MAX_PRODUCT_LIMBS];
} qbl_wide_transition_v0;

typedef struct qbl_wide_limb_demand_v0 {
    uint32_t required_pair_limbs;
    uint32_t provisioned_pair_limbs;
    uint32_t primitive;
    uint32_t reason;
} qbl_wide_limb_demand_v0;

uint32_t qbl_step_wide_v0(qbl_wide_custody_v0 *state,
                          uint32_t provisioned_pair_limbs,
                          qbl_wide_transition_v0 *transition,
                          qbl_wide_limb_demand_v0 *demand);

uint32_t qbl_reference_step_wide_v0(qbl_wide_custody_v0 *state,
                                    uint32_t provisioned_pair_limbs,
                                    qbl_wide_transition_v0 *transition,
                                    qbl_wide_limb_demand_v0 *demand);

uint32_t qbl_wide_used_pair_limbs(const qbl_wide_custody_v0 *state);
uint64_t qbl_wide_fingerprint64(const qbl_wide_custody_v0 *state);

#endif
