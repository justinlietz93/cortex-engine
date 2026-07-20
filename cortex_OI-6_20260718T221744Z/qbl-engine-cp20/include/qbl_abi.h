#ifndef QBL_ABI_H
#define QBL_ABI_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define QBL_ABI_VERSION_V0 UINT32_C(0x00010004)
#define QBL_MAX_U64_DOMAIN UINT64_C(59)

#define QBL_PAIR_U64_SIZE UINT32_C(16)
#define QBL_PAIR_U64_ALIGN UINT32_C(8)
#define QBL_PAIR_U64_U_OFFSET UINT32_C(0)
#define QBL_PAIR_U64_V_OFFSET UINT32_C(8)

#define QBL_INSPECT_STATE_U64_SIZE UINT32_C(40)
#define QBL_INSPECT_STATE_U64_ALIGN UINT32_C(8)
#define QBL_INSPECT_STATE_U64_U_OFFSET UINT32_C(0)
#define QBL_INSPECT_STATE_U64_V_OFFSET UINT32_C(8)
#define QBL_INSPECT_STATE_U64_DOMAIN_OFFSET UINT32_C(16)
#define QBL_INSPECT_STATE_U64_LOCAL_POSITION_OFFSET UINT32_C(24)
#define QBL_INSPECT_STATE_U64_QUARTER_TURNS_OFFSET UINT32_C(32)

#define QBL_INSPECTION_U64_SIZE UINT32_C(96)
#define QBL_INSPECTION_U64_ALIGN UINT32_C(8)
#define QBL_INSPECTION_U64_PRIMITIVE_OFFSET UINT32_C(0)
#define QBL_INSPECTION_U64_REASON_OFFSET UINT32_C(4)
#define QBL_INSPECTION_U64_CAN_B_OFFSET UINT32_C(8)
#define QBL_INSPECTION_U64_CAN_Q_OFFSET UINT32_C(12)
#define QBL_INSPECTION_U64_TERMINAL_POSITION_OFFSET UINT32_C(16)
#define QBL_INSPECTION_U64_PHASE_POSITIONS_OFFSET UINT32_C(24)
#define QBL_INSPECTION_U64_GLOBAL_POSITION_OFFSET UINT32_C(32)
#define QBL_INSPECTION_U64_CAPACITY_EXPONENT_OFFSET UINT32_C(40)
#define QBL_INSPECTION_U64_NEXT_U_OFFSET UINT32_C(48)
#define QBL_INSPECTION_U64_NEXT_V_OFFSET UINT32_C(56)
#define QBL_INSPECTION_U64_CURRENT_PRODUCT_LO_OFFSET UINT32_C(64)
#define QBL_INSPECTION_U64_CURRENT_PRODUCT_HI_OFFSET UINT32_C(72)
#define QBL_INSPECTION_U64_CANDIDATE_PRODUCT_LO_OFFSET UINT32_C(80)
#define QBL_INSPECTION_U64_CANDIDATE_PRODUCT_HI_OFFSET UINT32_C(88)

#define QBL_TRANSITION_U64_SIZE UINT32_C(96)
#define QBL_TRANSITION_U64_ALIGN UINT32_C(8)
#define QBL_TRANSITION_U64_PRIMITIVE_OFFSET UINT32_C(0)
#define QBL_TRANSITION_U64_REASON_OFFSET UINT32_C(4)
#define QBL_TRANSITION_U64_STATE_CHANGED_OFFSET UINT32_C(8)
#define QBL_TRANSITION_U64_BEFORE_PHASE_POSITIONS_OFFSET UINT32_C(16)
#define QBL_TRANSITION_U64_BEFORE_GLOBAL_POSITION_OFFSET UINT32_C(24)
#define QBL_TRANSITION_U64_BEFORE_CAPACITY_EXPONENT_OFFSET UINT32_C(32)
#define QBL_TRANSITION_U64_AFTER_PHASE_POSITIONS_OFFSET UINT32_C(40)
#define QBL_TRANSITION_U64_AFTER_GLOBAL_POSITION_OFFSET UINT32_C(48)
#define QBL_TRANSITION_U64_AFTER_CAPACITY_EXPONENT_OFFSET UINT32_C(56)
#define QBL_TRANSITION_U64_BEFORE_PRODUCT_LO_OFFSET UINT32_C(64)
#define QBL_TRANSITION_U64_BEFORE_PRODUCT_HI_OFFSET UINT32_C(72)
#define QBL_TRANSITION_U64_AFTER_PRODUCT_LO_OFFSET UINT32_C(80)
#define QBL_TRANSITION_U64_AFTER_PRODUCT_HI_OFFSET UINT32_C(88)

#define QBL_RETAINED_STATE_U64_SIZE UINT32_C(64)
#define QBL_RETAINED_STATE_U64_ALIGN UINT32_C(8)
#define QBL_RETAINED_STATE_U64_U_OFFSET UINT32_C(0)
#define QBL_RETAINED_STATE_U64_V_OFFSET UINT32_C(8)
#define QBL_RETAINED_STATE_U64_DOMAIN_OFFSET UINT32_C(16)
#define QBL_RETAINED_STATE_U64_LOCAL_POSITION_OFFSET UINT32_C(24)
#define QBL_RETAINED_STATE_U64_QUARTER_TURNS_OFFSET UINT32_C(32)
#define QBL_RETAINED_STATE_U64_WORD_BYTES_OFFSET UINT32_C(40)
#define QBL_RETAINED_STATE_U64_WORD_CAPACITY_OFFSET UINT32_C(48)
#define QBL_RETAINED_STATE_U64_WORD_LENGTH_OFFSET UINT32_C(56)


#define QBL_ORTHAD_AXIS_U128_SIZE UINT32_C(40)
#define QBL_ORTHAD_AXIS_U128_ALIGN UINT32_C(8)
#define QBL_ORTHAD_AXIS_U128_ORIGIN_PRODUCT_LO_OFFSET UINT32_C(0)
#define QBL_ORTHAD_AXIS_U128_ORIGIN_PRODUCT_HI_OFFSET UINT32_C(8)
#define QBL_ORTHAD_AXIS_U128_CURRENT_PRODUCT_LO_OFFSET UINT32_C(16)
#define QBL_ORTHAD_AXIS_U128_CURRENT_PRODUCT_HI_OFFSET UINT32_C(24)
#define QBL_ORTHAD_AXIS_U128_PHASE_QUADRANT_OFFSET UINT32_C(32)
#define QBL_ORTHAD_AXIS_U128_FLAGS_OFFSET UINT32_C(36)

#define QBL_ORTHAD_LOCAL_STATE_U64_SIZE UINT32_C(64)
#define QBL_ORTHAD_LOCAL_STATE_U64_ALIGN UINT32_C(8)
#define QBL_ORTHAD_LOCAL_STATE_U64_U_OFFSET UINT32_C(0)
#define QBL_ORTHAD_LOCAL_STATE_U64_V_OFFSET UINT32_C(8)
#define QBL_ORTHAD_LOCAL_STATE_U64_DOMAIN_OFFSET UINT32_C(16)
#define QBL_ORTHAD_LOCAL_STATE_U64_LOCAL_POSITION_OFFSET UINT32_C(24)
#define QBL_ORTHAD_LOCAL_STATE_U64_QUARTER_TURNS_OFFSET UINT32_C(32)
#define QBL_ORTHAD_LOCAL_STATE_U64_AXES_OFFSET UINT32_C(40)
#define QBL_ORTHAD_LOCAL_STATE_U64_AXIS_CAPACITY_OFFSET UINT32_C(48)
#define QBL_ORTHAD_LOCAL_STATE_U64_AXIS_COUNT_OFFSET UINT32_C(56)

#define QBL_ORTHAD_AXIS_ACTIVE UINT32_C(1)
#define QBL_ORTHAD_AXIS_LATCHED UINT32_C(2)

#define QBL_SNAPSHOT_MAGIC_SIZE UINT32_C(8)
#define QBL_SNAPSHOT_HEADER_SIZE UINT32_C(96)
#define QBL_SNAPSHOT_AXIS_SIZE UINT32_C(40)
#define QBL_SNAPSHOT_VERSION_V1 UINT32_C(1)
#define QBL_SNAPSHOT_CHECKSUM_OFFSET UINT32_C(80)

#define QBL_WORD_BITS_PER_PRIMITIVE UINT32_C(2)
#define QBL_WORD_PRIMITIVES_PER_BYTE UINT32_C(4)

typedef struct qbl_pair_u64 {
    uint64_t u;
    uint64_t v;
} qbl_pair_u64;

typedef struct qbl_inspect_state_u64 {
    uint64_t u;
    uint64_t v;
    uint64_t domain;
    uint64_t local_position;
    uint64_t quarter_turns;
} qbl_inspect_state_u64;

typedef struct qbl_inspection_u64 {
    uint32_t primitive;
    uint32_t reason;
    uint32_t can_b;
    uint32_t can_q;
    uint32_t terminal_position;
    uint32_t reserved;
    uint64_t phase_positions;
    uint64_t global_position;
    uint64_t capacity_exponent;
    uint64_t next_u;
    uint64_t next_v;
    uint64_t current_product_lo;
    uint64_t current_product_hi;
    uint64_t candidate_product_lo;
    uint64_t candidate_product_hi;
} qbl_inspection_u64;

typedef struct qbl_transition_u64 {
    uint32_t primitive;
    uint32_t reason;
    uint32_t state_changed;
    uint32_t reserved;
    uint64_t before_phase_positions;
    uint64_t before_global_position;
    uint64_t before_capacity_exponent;
    uint64_t after_phase_positions;
    uint64_t after_global_position;
    uint64_t after_capacity_exponent;
    uint64_t before_product_lo;
    uint64_t before_product_hi;
    uint64_t after_product_lo;
    uint64_t after_product_hi;
} qbl_transition_u64;

typedef qbl_inspect_state_u64 qbl_custody_state_u64;

typedef struct qbl_retained_state_u64 {
    uint64_t u;
    uint64_t v;
    uint64_t domain;
    uint64_t local_position;
    uint64_t quarter_turns;
    uint8_t *word_bytes;
    uint64_t word_capacity;
    uint64_t word_length;
} qbl_retained_state_u64;


typedef struct qbl_orthad_axis_u128 {
    uint64_t origin_product_lo;
    uint64_t origin_product_hi;
    uint64_t current_product_lo;
    uint64_t current_product_hi;
    uint32_t phase_quadrant;
    uint32_t flags;
} qbl_orthad_axis_u128;

typedef struct qbl_orthad_local_state_u64 {
    uint64_t u;
    uint64_t v;
    uint64_t domain;
    uint64_t local_position;
    uint64_t quarter_turns;
    qbl_orthad_axis_u128 *axes;
    uint64_t axis_capacity;
    uint64_t axis_count;
} qbl_orthad_local_state_u64;

enum qbl_status {
    QBL_STATUS_OK = 0,
    QBL_STATUS_NULL = 1,
    QBL_STATUS_INVALID_PAIR = 2,
    QBL_STATUS_OVERFLOW = 3,
    QBL_STATUS_INVALID_STATE = 4,
    QBL_STATUS_DOMAIN_RANGE = 5,
    QBL_STATUS_NEEDS_WIDE_PAIR = 6,
    QBL_STATUS_WORD_FULL = 7,
    QBL_STATUS_INVALID_WORD = 8,
    QBL_STATUS_ORTHAD_FULL = 9,
    QBL_STATUS_INVALID_ORTHAD = 10,
    QBL_STATUS_SNAPSHOT_BUFFER_SMALL = 11,
    QBL_STATUS_INVALID_SNAPSHOT = 12,
    QBL_STATUS_SNAPSHOT_CHECKSUM = 13,
    QBL_STATUS_SNAPSHOT_AXIS_CAPACITY = 14,
    QBL_STATUS_SNAPSHOT_VERSION = 15
};

enum qbl_primitive {
    QBL_PRIMITIVE_NONE = 0,
    QBL_PRIMITIVE_B = 1,
    QBL_PRIMITIVE_Q = 2,
    QBL_PRIMITIVE_L = 3
};

enum qbl_admission_reason {
    QBL_REASON_NONE = 0,
    QBL_REASON_B_NEXT_WITHIN_CAPACITY = 1,
    QBL_REASON_B_FINAL_CROSSING = 2,
    QBL_REASON_Q_B_BLOCKED_POSITION_AVAILABLE = 3,
    QBL_REASON_L_DOMAIN_SATURATED = 4
};

_Static_assert(sizeof(qbl_pair_u64) == QBL_PAIR_U64_SIZE,
               "qbl_pair_u64 size does not match ABI");
_Static_assert(_Alignof(qbl_pair_u64) == QBL_PAIR_U64_ALIGN,
               "qbl_pair_u64 alignment does not match ABI");
_Static_assert(offsetof(qbl_pair_u64, u) == QBL_PAIR_U64_U_OFFSET,
               "qbl_pair_u64.u offset does not match ABI");
_Static_assert(offsetof(qbl_pair_u64, v) == QBL_PAIR_U64_V_OFFSET,
               "qbl_pair_u64.v offset does not match ABI");

_Static_assert(sizeof(qbl_inspect_state_u64) == QBL_INSPECT_STATE_U64_SIZE,
               "qbl_inspect_state_u64 size does not match ABI");
_Static_assert(_Alignof(qbl_inspect_state_u64) == QBL_INSPECT_STATE_U64_ALIGN,
               "qbl_inspect_state_u64 alignment does not match ABI");
_Static_assert(offsetof(qbl_inspect_state_u64, u) ==
                   QBL_INSPECT_STATE_U64_U_OFFSET,
               "state.u offset does not match ABI");
_Static_assert(offsetof(qbl_inspect_state_u64, v) ==
                   QBL_INSPECT_STATE_U64_V_OFFSET,
               "state.v offset does not match ABI");
_Static_assert(offsetof(qbl_inspect_state_u64, domain) ==
                   QBL_INSPECT_STATE_U64_DOMAIN_OFFSET,
               "state.domain offset does not match ABI");
_Static_assert(offsetof(qbl_inspect_state_u64, local_position) ==
                   QBL_INSPECT_STATE_U64_LOCAL_POSITION_OFFSET,
               "state.local_position offset does not match ABI");
_Static_assert(offsetof(qbl_inspect_state_u64, quarter_turns) ==
                   QBL_INSPECT_STATE_U64_QUARTER_TURNS_OFFSET,
               "state.quarter_turns offset does not match ABI");

_Static_assert(sizeof(qbl_inspection_u64) == QBL_INSPECTION_U64_SIZE,
               "qbl_inspection_u64 size does not match ABI");
_Static_assert(_Alignof(qbl_inspection_u64) == QBL_INSPECTION_U64_ALIGN,
               "qbl_inspection_u64 alignment does not match ABI");
_Static_assert(offsetof(qbl_inspection_u64, primitive) ==
                   QBL_INSPECTION_U64_PRIMITIVE_OFFSET,
               "inspection.primitive offset does not match ABI");
_Static_assert(offsetof(qbl_inspection_u64, reason) ==
                   QBL_INSPECTION_U64_REASON_OFFSET,
               "inspection.reason offset does not match ABI");
_Static_assert(offsetof(qbl_inspection_u64, can_b) ==
                   QBL_INSPECTION_U64_CAN_B_OFFSET,
               "inspection.can_b offset does not match ABI");
_Static_assert(offsetof(qbl_inspection_u64, can_q) ==
                   QBL_INSPECTION_U64_CAN_Q_OFFSET,
               "inspection.can_q offset does not match ABI");
_Static_assert(offsetof(qbl_inspection_u64, terminal_position) ==
                   QBL_INSPECTION_U64_TERMINAL_POSITION_OFFSET,
               "inspection.terminal_position offset does not match ABI");
_Static_assert(offsetof(qbl_inspection_u64, phase_positions) ==
                   QBL_INSPECTION_U64_PHASE_POSITIONS_OFFSET,
               "inspection.phase_positions offset does not match ABI");
_Static_assert(offsetof(qbl_inspection_u64, global_position) ==
                   QBL_INSPECTION_U64_GLOBAL_POSITION_OFFSET,
               "inspection.global_position offset does not match ABI");
_Static_assert(offsetof(qbl_inspection_u64, capacity_exponent) ==
                   QBL_INSPECTION_U64_CAPACITY_EXPONENT_OFFSET,
               "inspection.capacity_exponent offset does not match ABI");
_Static_assert(offsetof(qbl_inspection_u64, next_u) ==
                   QBL_INSPECTION_U64_NEXT_U_OFFSET,
               "inspection.next_u offset does not match ABI");
_Static_assert(offsetof(qbl_inspection_u64, next_v) ==
                   QBL_INSPECTION_U64_NEXT_V_OFFSET,
               "inspection.next_v offset does not match ABI");
_Static_assert(offsetof(qbl_inspection_u64, current_product_lo) ==
                   QBL_INSPECTION_U64_CURRENT_PRODUCT_LO_OFFSET,
               "inspection.current_product_lo offset does not match ABI");
_Static_assert(offsetof(qbl_inspection_u64, current_product_hi) ==
                   QBL_INSPECTION_U64_CURRENT_PRODUCT_HI_OFFSET,
               "inspection.current_product_hi offset does not match ABI");
_Static_assert(offsetof(qbl_inspection_u64, candidate_product_lo) ==
                   QBL_INSPECTION_U64_CANDIDATE_PRODUCT_LO_OFFSET,
               "inspection.candidate_product_lo offset does not match ABI");
_Static_assert(offsetof(qbl_inspection_u64, candidate_product_hi) ==
                   QBL_INSPECTION_U64_CANDIDATE_PRODUCT_HI_OFFSET,
               "inspection.candidate_product_hi offset does not match ABI");


_Static_assert(sizeof(qbl_retained_state_u64) == QBL_RETAINED_STATE_U64_SIZE,
               "qbl_retained_state_u64 size does not match ABI");
_Static_assert(_Alignof(qbl_retained_state_u64) == QBL_RETAINED_STATE_U64_ALIGN,
               "qbl_retained_state_u64 alignment does not match ABI");
_Static_assert(offsetof(qbl_retained_state_u64, u) ==
                   QBL_RETAINED_STATE_U64_U_OFFSET,
               "retained.u offset does not match ABI");
_Static_assert(offsetof(qbl_retained_state_u64, v) ==
                   QBL_RETAINED_STATE_U64_V_OFFSET,
               "retained.v offset does not match ABI");
_Static_assert(offsetof(qbl_retained_state_u64, domain) ==
                   QBL_RETAINED_STATE_U64_DOMAIN_OFFSET,
               "retained.domain offset does not match ABI");
_Static_assert(offsetof(qbl_retained_state_u64, local_position) ==
                   QBL_RETAINED_STATE_U64_LOCAL_POSITION_OFFSET,
               "retained.local_position offset does not match ABI");
_Static_assert(offsetof(qbl_retained_state_u64, quarter_turns) ==
                   QBL_RETAINED_STATE_U64_QUARTER_TURNS_OFFSET,
               "retained.quarter_turns offset does not match ABI");
_Static_assert(offsetof(qbl_retained_state_u64, word_bytes) ==
                   QBL_RETAINED_STATE_U64_WORD_BYTES_OFFSET,
               "retained.word_bytes offset does not match ABI");
_Static_assert(offsetof(qbl_retained_state_u64, word_capacity) ==
                   QBL_RETAINED_STATE_U64_WORD_CAPACITY_OFFSET,
               "retained.word_capacity offset does not match ABI");
_Static_assert(offsetof(qbl_retained_state_u64, word_length) ==
                   QBL_RETAINED_STATE_U64_WORD_LENGTH_OFFSET,
               "retained.word_length offset does not match ABI");


_Static_assert(sizeof(qbl_orthad_axis_u128) == QBL_ORTHAD_AXIS_U128_SIZE,
               "qbl_orthad_axis_u128 size does not match ABI");
_Static_assert(_Alignof(qbl_orthad_axis_u128) == QBL_ORTHAD_AXIS_U128_ALIGN,
               "qbl_orthad_axis_u128 alignment does not match ABI");
_Static_assert(offsetof(qbl_orthad_axis_u128, origin_product_lo) ==
                   QBL_ORTHAD_AXIS_U128_ORIGIN_PRODUCT_LO_OFFSET,
               "orthad_axis.origin_product_lo offset does not match ABI");
_Static_assert(offsetof(qbl_orthad_axis_u128, origin_product_hi) ==
                   QBL_ORTHAD_AXIS_U128_ORIGIN_PRODUCT_HI_OFFSET,
               "orthad_axis.origin_product_hi offset does not match ABI");
_Static_assert(offsetof(qbl_orthad_axis_u128, current_product_lo) ==
                   QBL_ORTHAD_AXIS_U128_CURRENT_PRODUCT_LO_OFFSET,
               "orthad_axis.current_product_lo offset does not match ABI");
_Static_assert(offsetof(qbl_orthad_axis_u128, current_product_hi) ==
                   QBL_ORTHAD_AXIS_U128_CURRENT_PRODUCT_HI_OFFSET,
               "orthad_axis.current_product_hi offset does not match ABI");
_Static_assert(offsetof(qbl_orthad_axis_u128, phase_quadrant) ==
                   QBL_ORTHAD_AXIS_U128_PHASE_QUADRANT_OFFSET,
               "orthad_axis.phase_quadrant offset does not match ABI");
_Static_assert(offsetof(qbl_orthad_axis_u128, flags) ==
                   QBL_ORTHAD_AXIS_U128_FLAGS_OFFSET,
               "orthad_axis.flags offset does not match ABI");

_Static_assert(sizeof(qbl_orthad_local_state_u64) ==
                   QBL_ORTHAD_LOCAL_STATE_U64_SIZE,
               "qbl_orthad_local_state_u64 size does not match ABI");
_Static_assert(_Alignof(qbl_orthad_local_state_u64) ==
                   QBL_ORTHAD_LOCAL_STATE_U64_ALIGN,
               "qbl_orthad_local_state_u64 alignment does not match ABI");
_Static_assert(offsetof(qbl_orthad_local_state_u64, u) ==
                   QBL_ORTHAD_LOCAL_STATE_U64_U_OFFSET,
               "orthad_state.u offset does not match ABI");
_Static_assert(offsetof(qbl_orthad_local_state_u64, v) ==
                   QBL_ORTHAD_LOCAL_STATE_U64_V_OFFSET,
               "orthad_state.v offset does not match ABI");
_Static_assert(offsetof(qbl_orthad_local_state_u64, domain) ==
                   QBL_ORTHAD_LOCAL_STATE_U64_DOMAIN_OFFSET,
               "orthad_state.domain offset does not match ABI");
_Static_assert(offsetof(qbl_orthad_local_state_u64, local_position) ==
                   QBL_ORTHAD_LOCAL_STATE_U64_LOCAL_POSITION_OFFSET,
               "orthad_state.local_position offset does not match ABI");
_Static_assert(offsetof(qbl_orthad_local_state_u64, quarter_turns) ==
                   QBL_ORTHAD_LOCAL_STATE_U64_QUARTER_TURNS_OFFSET,
               "orthad_state.quarter_turns offset does not match ABI");
_Static_assert(offsetof(qbl_orthad_local_state_u64, axes) ==
                   QBL_ORTHAD_LOCAL_STATE_U64_AXES_OFFSET,
               "orthad_state.axes offset does not match ABI");
_Static_assert(offsetof(qbl_orthad_local_state_u64, axis_capacity) ==
                   QBL_ORTHAD_LOCAL_STATE_U64_AXIS_CAPACITY_OFFSET,
               "orthad_state.axis_capacity offset does not match ABI");
_Static_assert(offsetof(qbl_orthad_local_state_u64, axis_count) ==
                   QBL_ORTHAD_LOCAL_STATE_U64_AXIS_COUNT_OFFSET,
               "orthad_state.axis_count offset does not match ABI");

_Static_assert(sizeof(qbl_transition_u64) == QBL_TRANSITION_U64_SIZE,
               "qbl_transition_u64 size does not match ABI");
_Static_assert(_Alignof(qbl_transition_u64) == QBL_TRANSITION_U64_ALIGN,
               "qbl_transition_u64 alignment does not match ABI");
_Static_assert(offsetof(qbl_transition_u64, primitive) ==
                   QBL_TRANSITION_U64_PRIMITIVE_OFFSET,
               "transition.primitive offset does not match ABI");
_Static_assert(offsetof(qbl_transition_u64, reason) ==
                   QBL_TRANSITION_U64_REASON_OFFSET,
               "transition.reason offset does not match ABI");
_Static_assert(offsetof(qbl_transition_u64, state_changed) ==
                   QBL_TRANSITION_U64_STATE_CHANGED_OFFSET,
               "transition.state_changed offset does not match ABI");
_Static_assert(offsetof(qbl_transition_u64, before_phase_positions) ==
                   QBL_TRANSITION_U64_BEFORE_PHASE_POSITIONS_OFFSET,
               "transition.before_phase_positions offset does not match ABI");
_Static_assert(offsetof(qbl_transition_u64, before_global_position) ==
                   QBL_TRANSITION_U64_BEFORE_GLOBAL_POSITION_OFFSET,
               "transition.before_global_position offset does not match ABI");
_Static_assert(offsetof(qbl_transition_u64, before_capacity_exponent) ==
                   QBL_TRANSITION_U64_BEFORE_CAPACITY_EXPONENT_OFFSET,
               "transition.before_capacity_exponent offset does not match ABI");
_Static_assert(offsetof(qbl_transition_u64, after_phase_positions) ==
                   QBL_TRANSITION_U64_AFTER_PHASE_POSITIONS_OFFSET,
               "transition.after_phase_positions offset does not match ABI");
_Static_assert(offsetof(qbl_transition_u64, after_global_position) ==
                   QBL_TRANSITION_U64_AFTER_GLOBAL_POSITION_OFFSET,
               "transition.after_global_position offset does not match ABI");
_Static_assert(offsetof(qbl_transition_u64, after_capacity_exponent) ==
                   QBL_TRANSITION_U64_AFTER_CAPACITY_EXPONENT_OFFSET,
               "transition.after_capacity_exponent offset does not match ABI");
_Static_assert(offsetof(qbl_transition_u64, before_product_lo) ==
                   QBL_TRANSITION_U64_BEFORE_PRODUCT_LO_OFFSET,
               "transition.before_product_lo offset does not match ABI");
_Static_assert(offsetof(qbl_transition_u64, before_product_hi) ==
                   QBL_TRANSITION_U64_BEFORE_PRODUCT_HI_OFFSET,
               "transition.before_product_hi offset does not match ABI");
_Static_assert(offsetof(qbl_transition_u64, after_product_lo) ==
                   QBL_TRANSITION_U64_AFTER_PRODUCT_LO_OFFSET,
               "transition.after_product_lo offset does not match ABI");
_Static_assert(offsetof(qbl_transition_u64, after_product_hi) ==
                   QBL_TRANSITION_U64_AFTER_PRODUCT_HI_OFFSET,
               "transition.after_product_hi offset does not match ABI");

uint32_t qbl_kernel_abi_version(void);
uint32_t qbl_kernel_pair_size(void);
uint32_t qbl_kernel_pair_align(void);
uint32_t qbl_kernel_pair_u_offset(void);
uint32_t qbl_kernel_pair_v_offset(void);
uint32_t qbl_b_u64(qbl_pair_u64 *pair);

uint32_t qbl_kernel_inspect_state_size(void);
uint32_t qbl_kernel_inspect_state_align(void);
uint32_t qbl_kernel_inspect_state_u_offset(void);
uint32_t qbl_kernel_inspect_state_v_offset(void);
uint32_t qbl_kernel_inspect_state_domain_offset(void);
uint32_t qbl_kernel_inspect_state_local_position_offset(void);
uint32_t qbl_kernel_inspect_state_quarter_turns_offset(void);
uint32_t qbl_kernel_inspection_size(void);
uint32_t qbl_kernel_inspection_align(void);
uint32_t qbl_kernel_inspection_primitive_offset(void);
uint32_t qbl_kernel_inspection_reason_offset(void);
uint32_t qbl_kernel_inspection_can_b_offset(void);
uint32_t qbl_kernel_inspection_can_q_offset(void);
uint32_t qbl_kernel_inspection_terminal_position_offset(void);
uint32_t qbl_kernel_inspection_phase_positions_offset(void);
uint32_t qbl_kernel_inspection_global_position_offset(void);
uint32_t qbl_kernel_inspection_capacity_exponent_offset(void);
uint32_t qbl_kernel_inspection_next_u_offset(void);
uint32_t qbl_kernel_inspection_next_v_offset(void);
uint32_t qbl_kernel_inspection_current_product_lo_offset(void);
uint32_t qbl_kernel_inspection_current_product_hi_offset(void);
uint32_t qbl_kernel_inspection_candidate_product_lo_offset(void);
uint32_t qbl_kernel_inspection_candidate_product_hi_offset(void);

uint32_t qbl_inspect_u64(const qbl_inspect_state_u64 *state,
                         qbl_inspection_u64 *inspection);

uint32_t qbl_kernel_transition_size(void);
uint32_t qbl_kernel_transition_align(void);
uint32_t qbl_kernel_transition_primitive_offset(void);
uint32_t qbl_kernel_transition_reason_offset(void);
uint32_t qbl_kernel_transition_state_changed_offset(void);
uint32_t qbl_kernel_transition_before_phase_positions_offset(void);
uint32_t qbl_kernel_transition_before_global_position_offset(void);
uint32_t qbl_kernel_transition_before_capacity_exponent_offset(void);
uint32_t qbl_kernel_transition_after_phase_positions_offset(void);
uint32_t qbl_kernel_transition_after_global_position_offset(void);
uint32_t qbl_kernel_transition_after_capacity_exponent_offset(void);
uint32_t qbl_kernel_transition_before_product_lo_offset(void);
uint32_t qbl_kernel_transition_before_product_hi_offset(void);
uint32_t qbl_kernel_transition_after_product_lo_offset(void);
uint32_t qbl_kernel_transition_after_product_hi_offset(void);
uint32_t qbl_step_u64(qbl_custody_state_u64 *state,
                      qbl_transition_u64 *transition);

uint32_t qbl_kernel_retained_state_size(void);
uint32_t qbl_kernel_retained_state_align(void);
uint32_t qbl_kernel_retained_state_u_offset(void);
uint32_t qbl_kernel_retained_state_v_offset(void);
uint32_t qbl_kernel_retained_state_domain_offset(void);
uint32_t qbl_kernel_retained_state_local_position_offset(void);
uint32_t qbl_kernel_retained_state_quarter_turns_offset(void);
uint32_t qbl_kernel_retained_state_word_bytes_offset(void);
uint32_t qbl_kernel_retained_state_word_capacity_offset(void);
uint32_t qbl_kernel_retained_state_word_length_offset(void);
uint32_t qbl_step_record_u64(qbl_retained_state_u64 *state,
                             qbl_transition_u64 *transition);

uint32_t qbl_kernel_orthad_axis_size(void);
uint32_t qbl_kernel_orthad_axis_align(void);
uint32_t qbl_kernel_orthad_local_state_size(void);
uint32_t qbl_kernel_orthad_local_state_align(void);
uint32_t qbl_step_orthad_local_u64(qbl_orthad_local_state_u64 *state,
                                   qbl_transition_u64 *transition);

uint32_t qbl_snapshot_measure_u64(const qbl_orthad_local_state_u64 *state,
                                  uint64_t *size_out);
uint32_t qbl_snapshot_write_u64(const qbl_orthad_local_state_u64 *state,
                                uint8_t *buffer, uint64_t capacity,
                                uint64_t *written_out);
uint32_t qbl_snapshot_read_u64(const uint8_t *buffer, uint64_t length,
                               qbl_orthad_local_state_u64 *state);
uint64_t qbl_snapshot_crc64_ecma(const uint8_t *bytes, uint64_t length);

uint32_t qbl_word_get_u2(const uint8_t *bytes, uint64_t length,
                         uint64_t index, uint32_t *primitive);

uint32_t qbl_reference_b_u64(qbl_pair_u64 *pair);
uint32_t qbl_reference_inspect_u64(const qbl_inspect_state_u64 *state,
                                   qbl_inspection_u64 *inspection);
uint32_t qbl_reference_step_u64(qbl_custody_state_u64 *state,
                                qbl_transition_u64 *transition);
uint32_t qbl_reference_step_record_u64(qbl_retained_state_u64 *state,
                                       qbl_transition_u64 *transition);
uint32_t qbl_reference_step_orthad_local_u64(
    qbl_orthad_local_state_u64 *state, qbl_transition_u64 *transition);

#ifdef __cplusplus
}
#endif

#endif
