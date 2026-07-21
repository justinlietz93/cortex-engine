#![no_std]

use core::mem::{align_of, offset_of, size_of};

pub const QBL_ABI_VERSION_V0: u32 = 0x0001_0004;
pub const QBL_MAX_U64_DOMAIN: u64 = 59;

pub const QBL_PAIR_U64_SIZE: usize = 16;
pub const QBL_PAIR_U64_ALIGN: usize = 8;
pub const QBL_PAIR_U64_U_OFFSET: usize = 0;
pub const QBL_PAIR_U64_V_OFFSET: usize = 8;

pub const QBL_INSPECT_STATE_U64_SIZE: usize = 40;
pub const QBL_INSPECT_STATE_U64_ALIGN: usize = 8;
pub const QBL_INSPECT_STATE_U64_U_OFFSET: usize = 0;
pub const QBL_INSPECT_STATE_U64_V_OFFSET: usize = 8;
pub const QBL_INSPECT_STATE_U64_DOMAIN_OFFSET: usize = 16;
pub const QBL_INSPECT_STATE_U64_LOCAL_POSITION_OFFSET: usize = 24;
pub const QBL_INSPECT_STATE_U64_QUARTER_TURNS_OFFSET: usize = 32;

pub const QBL_INSPECTION_U64_SIZE: usize = 96;
pub const QBL_INSPECTION_U64_ALIGN: usize = 8;
pub const QBL_INSPECTION_U64_PRIMITIVE_OFFSET: usize = 0;
pub const QBL_INSPECTION_U64_REASON_OFFSET: usize = 4;
pub const QBL_INSPECTION_U64_CAN_B_OFFSET: usize = 8;
pub const QBL_INSPECTION_U64_CAN_Q_OFFSET: usize = 12;
pub const QBL_INSPECTION_U64_TERMINAL_POSITION_OFFSET: usize = 16;
pub const QBL_INSPECTION_U64_PHASE_POSITIONS_OFFSET: usize = 24;
pub const QBL_INSPECTION_U64_GLOBAL_POSITION_OFFSET: usize = 32;
pub const QBL_INSPECTION_U64_CAPACITY_EXPONENT_OFFSET: usize = 40;
pub const QBL_INSPECTION_U64_NEXT_U_OFFSET: usize = 48;
pub const QBL_INSPECTION_U64_NEXT_V_OFFSET: usize = 56;
pub const QBL_INSPECTION_U64_CURRENT_PRODUCT_LO_OFFSET: usize = 64;
pub const QBL_INSPECTION_U64_CURRENT_PRODUCT_HI_OFFSET: usize = 72;
pub const QBL_INSPECTION_U64_CANDIDATE_PRODUCT_LO_OFFSET: usize = 80;
pub const QBL_INSPECTION_U64_CANDIDATE_PRODUCT_HI_OFFSET: usize = 88;

pub const QBL_TRANSITION_U64_SIZE: usize = 96;
pub const QBL_TRANSITION_U64_ALIGN: usize = 8;
pub const QBL_TRANSITION_U64_PRIMITIVE_OFFSET: usize = 0;
pub const QBL_TRANSITION_U64_REASON_OFFSET: usize = 4;
pub const QBL_TRANSITION_U64_STATE_CHANGED_OFFSET: usize = 8;
pub const QBL_TRANSITION_U64_BEFORE_PHASE_POSITIONS_OFFSET: usize = 16;
pub const QBL_TRANSITION_U64_BEFORE_GLOBAL_POSITION_OFFSET: usize = 24;
pub const QBL_TRANSITION_U64_BEFORE_CAPACITY_EXPONENT_OFFSET: usize = 32;
pub const QBL_TRANSITION_U64_AFTER_PHASE_POSITIONS_OFFSET: usize = 40;
pub const QBL_TRANSITION_U64_AFTER_GLOBAL_POSITION_OFFSET: usize = 48;
pub const QBL_TRANSITION_U64_AFTER_CAPACITY_EXPONENT_OFFSET: usize = 56;
pub const QBL_TRANSITION_U64_BEFORE_PRODUCT_LO_OFFSET: usize = 64;
pub const QBL_TRANSITION_U64_BEFORE_PRODUCT_HI_OFFSET: usize = 72;
pub const QBL_TRANSITION_U64_AFTER_PRODUCT_LO_OFFSET: usize = 80;
pub const QBL_TRANSITION_U64_AFTER_PRODUCT_HI_OFFSET: usize = 88;

pub const QBL_RETAINED_STATE_U64_SIZE: usize = 64;
pub const QBL_RETAINED_STATE_U64_ALIGN: usize = 8;
pub const QBL_RETAINED_STATE_U64_U_OFFSET: usize = 0;
pub const QBL_RETAINED_STATE_U64_V_OFFSET: usize = 8;
pub const QBL_RETAINED_STATE_U64_DOMAIN_OFFSET: usize = 16;
pub const QBL_RETAINED_STATE_U64_LOCAL_POSITION_OFFSET: usize = 24;
pub const QBL_RETAINED_STATE_U64_QUARTER_TURNS_OFFSET: usize = 32;
pub const QBL_RETAINED_STATE_U64_WORD_BYTES_OFFSET: usize = 40;
pub const QBL_RETAINED_STATE_U64_WORD_CAPACITY_OFFSET: usize = 48;
pub const QBL_RETAINED_STATE_U64_WORD_LENGTH_OFFSET: usize = 56;


pub const QBL_ORTHAD_AXIS_U128_SIZE: usize = 40;
pub const QBL_ORTHAD_AXIS_U128_ALIGN: usize = 8;
pub const QBL_ORTHAD_AXIS_ACTIVE: u32 = 1;
pub const QBL_ORTHAD_AXIS_LATCHED: u32 = 2;

pub const QBL_SNAPSHOT_MAGIC: [u8; 8] = *b"QBLSNP01";
pub const QBL_SNAPSHOT_HEADER_SIZE: usize = 96;
pub const QBL_SNAPSHOT_AXIS_SIZE: usize = 40;
pub const QBL_SNAPSHOT_VERSION_V1: u32 = 1;
pub const QBL_SNAPSHOT_CHECKSUM_OFFSET: usize = 80;

pub const QBL_ORTHAD_LOCAL_STATE_U64_SIZE: usize = 64;
pub const QBL_ORTHAD_LOCAL_STATE_U64_ALIGN: usize = 8;

pub const QBL_WORD_BITS_PER_PRIMITIVE: usize = 2;
pub const QBL_WORD_PRIMITIVES_PER_BYTE: usize = 4;

#[repr(C)]
#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct QblPairU64 {
    pub u: u64,
    pub v: u64,
}

impl QblPairU64 {
    pub const fn new(u: u64, v: u64) -> Self {
        Self { u, v }
    }
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct QblInspectStateU64 {
    pub u: u64,
    pub v: u64,
    pub domain: u64,
    pub local_position: u64,
    pub quarter_turns: u64,
}

impl QblInspectStateU64 {
    pub const fn new(
        domain: u64,
        local_position: u64,
        quarter_turns: u64,
        u: u64,
        v: u64,
    ) -> Self {
        Self {
            u,
            v,
            domain,
            local_position,
            quarter_turns,
        }
    }
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, Eq, PartialEq)]
pub struct QblInspectionU64 {
    pub primitive: u32,
    pub reason: u32,
    pub can_b: u32,
    pub can_q: u32,
    pub terminal_position: u32,
    pub reserved: u32,
    pub phase_positions: u64,
    pub global_position: u64,
    pub capacity_exponent: u64,
    pub next_u: u64,
    pub next_v: u64,
    pub current_product_lo: u64,
    pub current_product_hi: u64,
    pub candidate_product_lo: u64,
    pub candidate_product_hi: u64,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, Eq, PartialEq)]
pub struct QblTransitionU64 {
    pub primitive: u32,
    pub reason: u32,
    pub state_changed: u32,
    pub reserved: u32,
    pub before_phase_positions: u64,
    pub before_global_position: u64,
    pub before_capacity_exponent: u64,
    pub after_phase_positions: u64,
    pub after_global_position: u64,
    pub after_capacity_exponent: u64,
    pub before_product_lo: u64,
    pub before_product_hi: u64,
    pub after_product_lo: u64,
    pub after_product_hi: u64,
}

pub type QblCustodyStateU64 = QblInspectStateU64;

#[repr(C)]
#[derive(Debug)]
pub struct QblRetainedStateU64 {
    pub u: u64,
    pub v: u64,
    pub domain: u64,
    pub local_position: u64,
    pub quarter_turns: u64,
    pub word_bytes: *mut u8,
    pub word_capacity: u64,
    pub word_length: u64,
}

impl QblRetainedStateU64 {
    pub fn new(
        domain: u64,
        local_position: u64,
        quarter_turns: u64,
        u: u64,
        v: u64,
        word_bytes: *mut u8,
        word_capacity: u64,
        word_length: u64,
    ) -> Self {
        Self {
            u,
            v,
            domain,
            local_position,
            quarter_turns,
            word_bytes,
            word_capacity,
            word_length,
        }
    }
}


#[repr(C)]
#[derive(Clone, Copy, Debug, Default, Eq, PartialEq)]
pub struct QblOrthadAxisU128 {
    pub origin_product_lo: u64,
    pub origin_product_hi: u64,
    pub current_product_lo: u64,
    pub current_product_hi: u64,
    pub phase_quadrant: u32,
    pub flags: u32,
}

impl QblOrthadAxisU128 {
    pub const fn identity(product_lo: u64, product_hi: u64) -> Self {
        Self {
            origin_product_lo: product_lo,
            origin_product_hi: product_hi,
            current_product_lo: product_lo,
            current_product_hi: product_hi,
            phase_quadrant: 0,
            flags: QBL_ORTHAD_AXIS_ACTIVE,
        }
    }
}

#[repr(C)]
#[derive(Debug)]
pub struct QblOrthadLocalStateU64 {
    pub u: u64,
    pub v: u64,
    pub domain: u64,
    pub local_position: u64,
    pub quarter_turns: u64,
    pub axes: *mut QblOrthadAxisU128,
    pub axis_capacity: u64,
    pub axis_count: u64,
}

impl QblOrthadLocalStateU64 {
    pub fn new(
        domain: u64,
        local_position: u64,
        quarter_turns: u64,
        u: u64,
        v: u64,
        axes: *mut QblOrthadAxisU128,
        axis_capacity: u64,
        axis_count: u64,
    ) -> Self {
        Self {
            u, v, domain, local_position, quarter_turns, axes, axis_capacity, axis_count,
        }
    }
}

#[repr(transparent)]
#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct QblStatus(pub u32);

impl QblStatus {
    pub const OK: Self = Self(0);
    pub const NULL: Self = Self(1);
    pub const INVALID_PAIR: Self = Self(2);
    pub const OVERFLOW: Self = Self(3);
    pub const INVALID_STATE: Self = Self(4);
    pub const DOMAIN_RANGE: Self = Self(5);
    pub const NEEDS_WIDE_PAIR: Self = Self(6);
    pub const WORD_FULL: Self = Self(7);
    pub const INVALID_WORD: Self = Self(8);
    pub const ORTHAD_FULL: Self = Self(9);
    pub const INVALID_ORTHAD: Self = Self(10);
    pub const SNAPSHOT_BUFFER_SMALL: Self = Self(11);
    pub const INVALID_SNAPSHOT: Self = Self(12);
    pub const SNAPSHOT_CHECKSUM: Self = Self(13);
    pub const SNAPSHOT_AXIS_CAPACITY: Self = Self(14);
    pub const SNAPSHOT_VERSION: Self = Self(15);
    pub const NEEDS_MORE_LIMBS: Self = Self(16);
    pub const WIDE_EXHAUSTED: Self = Self(17);

    pub const fn is_ok(self) -> bool {
        self.0 == Self::OK.0
    }
}

#[repr(transparent)]
#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct QblPrimitive(pub u32);

impl QblPrimitive {
    pub const NONE: Self = Self(0);
    pub const B: Self = Self(1);
    pub const Q: Self = Self(2);
    pub const L: Self = Self(3);
}

#[repr(transparent)]
#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct QblAdmissionReason(pub u32);

impl QblAdmissionReason {
    pub const NONE: Self = Self(0);
    pub const B_NEXT_WITHIN_CAPACITY: Self = Self(1);
    pub const B_FINAL_CROSSING: Self = Self(2);
    pub const Q_B_BLOCKED_POSITION_AVAILABLE: Self = Self(3);
    pub const L_DOMAIN_SATURATED: Self = Self(4);
}

const _: [(); QBL_PAIR_U64_SIZE] = [(); size_of::<QblPairU64>()];
const _: [(); QBL_PAIR_U64_ALIGN] = [(); align_of::<QblPairU64>()];
const _: [(); QBL_PAIR_U64_U_OFFSET] = [(); offset_of!(QblPairU64, u)];
const _: [(); QBL_PAIR_U64_V_OFFSET] = [(); offset_of!(QblPairU64, v)];

const _: [(); QBL_INSPECT_STATE_U64_SIZE] = [(); size_of::<QblInspectStateU64>()];
const _: [(); QBL_INSPECT_STATE_U64_ALIGN] = [(); align_of::<QblInspectStateU64>()];
const _: [(); QBL_INSPECT_STATE_U64_U_OFFSET] = [(); offset_of!(QblInspectStateU64, u)];
const _: [(); QBL_INSPECT_STATE_U64_V_OFFSET] = [(); offset_of!(QblInspectStateU64, v)];
const _: [(); QBL_INSPECT_STATE_U64_DOMAIN_OFFSET] =
    [(); offset_of!(QblInspectStateU64, domain)];
const _: [(); QBL_INSPECT_STATE_U64_LOCAL_POSITION_OFFSET] =
    [(); offset_of!(QblInspectStateU64, local_position)];
const _: [(); QBL_INSPECT_STATE_U64_QUARTER_TURNS_OFFSET] =
    [(); offset_of!(QblInspectStateU64, quarter_turns)];

const _: [(); QBL_INSPECTION_U64_SIZE] = [(); size_of::<QblInspectionU64>()];
const _: [(); QBL_INSPECTION_U64_ALIGN] = [(); align_of::<QblInspectionU64>()];
const _: [(); QBL_INSPECTION_U64_PRIMITIVE_OFFSET] =
    [(); offset_of!(QblInspectionU64, primitive)];
const _: [(); QBL_INSPECTION_U64_REASON_OFFSET] =
    [(); offset_of!(QblInspectionU64, reason)];
const _: [(); QBL_INSPECTION_U64_CAN_B_OFFSET] =
    [(); offset_of!(QblInspectionU64, can_b)];
const _: [(); QBL_INSPECTION_U64_CAN_Q_OFFSET] =
    [(); offset_of!(QblInspectionU64, can_q)];
const _: [(); QBL_INSPECTION_U64_TERMINAL_POSITION_OFFSET] =
    [(); offset_of!(QblInspectionU64, terminal_position)];
const _: [(); QBL_INSPECTION_U64_PHASE_POSITIONS_OFFSET] =
    [(); offset_of!(QblInspectionU64, phase_positions)];
const _: [(); QBL_INSPECTION_U64_GLOBAL_POSITION_OFFSET] =
    [(); offset_of!(QblInspectionU64, global_position)];
const _: [(); QBL_INSPECTION_U64_CAPACITY_EXPONENT_OFFSET] =
    [(); offset_of!(QblInspectionU64, capacity_exponent)];
const _: [(); QBL_INSPECTION_U64_NEXT_U_OFFSET] =
    [(); offset_of!(QblInspectionU64, next_u)];
const _: [(); QBL_INSPECTION_U64_NEXT_V_OFFSET] =
    [(); offset_of!(QblInspectionU64, next_v)];
const _: [(); QBL_INSPECTION_U64_CURRENT_PRODUCT_LO_OFFSET] =
    [(); offset_of!(QblInspectionU64, current_product_lo)];
const _: [(); QBL_INSPECTION_U64_CURRENT_PRODUCT_HI_OFFSET] =
    [(); offset_of!(QblInspectionU64, current_product_hi)];
const _: [(); QBL_INSPECTION_U64_CANDIDATE_PRODUCT_LO_OFFSET] =
    [(); offset_of!(QblInspectionU64, candidate_product_lo)];
const _: [(); QBL_INSPECTION_U64_CANDIDATE_PRODUCT_HI_OFFSET] =
    [(); offset_of!(QblInspectionU64, candidate_product_hi)];


const _: [(); QBL_RETAINED_STATE_U64_SIZE] = [(); size_of::<QblRetainedStateU64>()];
const _: [(); QBL_RETAINED_STATE_U64_ALIGN] = [(); align_of::<QblRetainedStateU64>()];
const _: [(); QBL_RETAINED_STATE_U64_U_OFFSET] =
    [(); offset_of!(QblRetainedStateU64, u)];
const _: [(); QBL_RETAINED_STATE_U64_V_OFFSET] =
    [(); offset_of!(QblRetainedStateU64, v)];
const _: [(); QBL_RETAINED_STATE_U64_DOMAIN_OFFSET] =
    [(); offset_of!(QblRetainedStateU64, domain)];
const _: [(); QBL_RETAINED_STATE_U64_LOCAL_POSITION_OFFSET] =
    [(); offset_of!(QblRetainedStateU64, local_position)];
const _: [(); QBL_RETAINED_STATE_U64_QUARTER_TURNS_OFFSET] =
    [(); offset_of!(QblRetainedStateU64, quarter_turns)];
const _: [(); QBL_RETAINED_STATE_U64_WORD_BYTES_OFFSET] =
    [(); offset_of!(QblRetainedStateU64, word_bytes)];
const _: [(); QBL_RETAINED_STATE_U64_WORD_CAPACITY_OFFSET] =
    [(); offset_of!(QblRetainedStateU64, word_capacity)];
const _: [(); QBL_RETAINED_STATE_U64_WORD_LENGTH_OFFSET] =
    [(); offset_of!(QblRetainedStateU64, word_length)];


const _: [(); QBL_ORTHAD_AXIS_U128_SIZE] = [(); size_of::<QblOrthadAxisU128>()];
const _: [(); QBL_ORTHAD_AXIS_U128_ALIGN] = [(); align_of::<QblOrthadAxisU128>()];
const _: [(); QBL_ORTHAD_LOCAL_STATE_U64_SIZE] =
    [(); size_of::<QblOrthadLocalStateU64>()];
const _: [(); QBL_ORTHAD_LOCAL_STATE_U64_ALIGN] =
    [(); align_of::<QblOrthadLocalStateU64>()];

const _: [(); QBL_TRANSITION_U64_SIZE] = [(); size_of::<QblTransitionU64>()];
const _: [(); QBL_TRANSITION_U64_ALIGN] = [(); align_of::<QblTransitionU64>()];
const _: [(); QBL_TRANSITION_U64_PRIMITIVE_OFFSET] =
    [(); offset_of!(QblTransitionU64, primitive)];
const _: [(); QBL_TRANSITION_U64_REASON_OFFSET] =
    [(); offset_of!(QblTransitionU64, reason)];
const _: [(); QBL_TRANSITION_U64_STATE_CHANGED_OFFSET] =
    [(); offset_of!(QblTransitionU64, state_changed)];
const _: [(); QBL_TRANSITION_U64_BEFORE_PHASE_POSITIONS_OFFSET] =
    [(); offset_of!(QblTransitionU64, before_phase_positions)];
const _: [(); QBL_TRANSITION_U64_BEFORE_GLOBAL_POSITION_OFFSET] =
    [(); offset_of!(QblTransitionU64, before_global_position)];
const _: [(); QBL_TRANSITION_U64_BEFORE_CAPACITY_EXPONENT_OFFSET] =
    [(); offset_of!(QblTransitionU64, before_capacity_exponent)];
const _: [(); QBL_TRANSITION_U64_AFTER_PHASE_POSITIONS_OFFSET] =
    [(); offset_of!(QblTransitionU64, after_phase_positions)];
const _: [(); QBL_TRANSITION_U64_AFTER_GLOBAL_POSITION_OFFSET] =
    [(); offset_of!(QblTransitionU64, after_global_position)];
const _: [(); QBL_TRANSITION_U64_AFTER_CAPACITY_EXPONENT_OFFSET] =
    [(); offset_of!(QblTransitionU64, after_capacity_exponent)];
const _: [(); QBL_TRANSITION_U64_BEFORE_PRODUCT_LO_OFFSET] =
    [(); offset_of!(QblTransitionU64, before_product_lo)];
const _: [(); QBL_TRANSITION_U64_BEFORE_PRODUCT_HI_OFFSET] =
    [(); offset_of!(QblTransitionU64, before_product_hi)];
const _: [(); QBL_TRANSITION_U64_AFTER_PRODUCT_LO_OFFSET] =
    [(); offset_of!(QblTransitionU64, after_product_lo)];
const _: [(); QBL_TRANSITION_U64_AFTER_PRODUCT_HI_OFFSET] =
    [(); offset_of!(QblTransitionU64, after_product_hi)];

pub const QBL_WIDE_MAX_PAIR_LIMBS: usize = 4;
pub const QBL_WIDE_MAX_PRODUCT_LIMBS: usize = 8;

#[repr(C)]
#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct QblWideCustodyV0 {
    pub u: [u64; QBL_WIDE_MAX_PAIR_LIMBS],
    pub v: [u64; QBL_WIDE_MAX_PAIR_LIMBS],
    pub domain: u64,
    pub local_position: u64,
    pub quarter_turns: u64,
}

impl QblWideCustodyV0 {
    pub const fn identity() -> Self {
        Self {
            u: [1, 0, 0, 0],
            v: [1, 0, 0, 0],
            domain: 0,
            local_position: 0,
            quarter_turns: 0,
        }
    }
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct QblWideTransitionV0 {
    pub primitive: u32,
    pub reason: u32,
    pub state_changed: u32,
    pub reserved: u32,
    pub before_pair_limbs: u32,
    pub after_pair_limbs: u32,
    pub before_product_limbs: u32,
    pub after_product_limbs: u32,
    pub before_phase_positions: u64,
    pub before_global_position: u64,
    pub before_capacity_exponent: u64,
    pub after_phase_positions: u64,
    pub after_global_position: u64,
    pub after_capacity_exponent: u64,
    pub before_product: [u64; QBL_WIDE_MAX_PRODUCT_LIMBS],
    pub after_product: [u64; QBL_WIDE_MAX_PRODUCT_LIMBS],
}

impl Default for QblWideTransitionV0 {
    fn default() -> Self {
        Self {
            primitive: 0,
            reason: 0,
            state_changed: 0,
            reserved: 0,
            before_pair_limbs: 0,
            after_pair_limbs: 0,
            before_product_limbs: 0,
            after_product_limbs: 0,
            before_phase_positions: 0,
            before_global_position: 0,
            before_capacity_exponent: 0,
            after_phase_positions: 0,
            after_global_position: 0,
            after_capacity_exponent: 0,
            before_product: [0; QBL_WIDE_MAX_PRODUCT_LIMBS],
            after_product: [0; QBL_WIDE_MAX_PRODUCT_LIMBS],
        }
    }
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, Eq, PartialEq)]
pub struct QblWideLimbDemandV0 {
    pub required_pair_limbs: u32,
    pub provisioned_pair_limbs: u32,
    pub primitive: u32,
    pub reason: u32,
}
