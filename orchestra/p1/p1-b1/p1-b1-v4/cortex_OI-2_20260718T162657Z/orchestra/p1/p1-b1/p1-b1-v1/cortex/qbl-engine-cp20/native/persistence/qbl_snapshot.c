#include "qbl_abi.h"

#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

static const uint8_t QBL_SNAPSHOT_MAGIC[QBL_SNAPSHOT_MAGIC_SIZE] = {
    'Q', 'B', 'L', 'S', 'N', 'P', '0', '1'
};

static int ranges_overlap(uintptr_t a, size_t a_size,
                          uintptr_t b, size_t b_size) {
    if (a_size == 0 || b_size == 0) {
        return 0;
    }
    if (a <= b) {
        return b - a < a_size;
    }
    return a - b < b_size;
}

static void put_u32_le(uint8_t *p, uint32_t value) {
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
    p[2] = (uint8_t)(value >> 16);
    p[3] = (uint8_t)(value >> 24);
}

static void put_u64_le(uint8_t *p, uint64_t value) {
    for (unsigned i = 0; i < 8; ++i) {
        p[i] = (uint8_t)(value >> (i * 8));
    }
}

static uint32_t get_u32_le(const uint8_t *p) {
    return (uint32_t)p[0] |
           ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) |
           ((uint32_t)p[3] << 24);
}

static uint64_t get_u64_le(const uint8_t *p) {
    uint64_t value = 0;
    for (unsigned i = 0; i < 8; ++i) {
        value |= (uint64_t)p[i] << (i * 8);
    }
    return value;
}

static uint64_t crc64_update(uint64_t crc, uint8_t byte) {
    crc ^= (uint64_t)byte << 56;
    for (unsigned bit = 0; bit < 8; ++bit) {
        crc = (crc & UINT64_C(0x8000000000000000)) != 0
                  ? (crc << 1) ^ UINT64_C(0x42F0E1EBA9EA3693)
                  : crc << 1;
    }
    return crc;
}

uint64_t qbl_snapshot_crc64_ecma(const uint8_t *bytes, uint64_t length) {
    if (bytes == NULL && length != 0) {
        return 0;
    }
    uint64_t crc = 0;
    for (uint64_t i = 0; i < length; ++i) {
        crc = crc64_update(crc, bytes[i]);
    }
    return crc;
}

static uint64_t snapshot_crc(const uint8_t *bytes, uint64_t length) {
    uint64_t crc = 0;
    for (uint64_t i = 0; i < length; ++i) {
        const int checksum_byte =
            i >= QBL_SNAPSHOT_CHECKSUM_OFFSET &&
            i < QBL_SNAPSHOT_CHECKSUM_OFFSET + UINT64_C(8);
        crc = crc64_update(crc, checksum_byte ? 0 : bytes[i]);
    }
    return crc;
}

static int product_nonzero(uint64_t lo, uint64_t hi) {
    return lo != 0 || hi != 0;
}

static int product_matches_pair(uint64_t u, uint64_t v,
                                uint64_t lo, uint64_t hi) {
    const __uint128_t product = (__uint128_t)u * (__uint128_t)v;
    return lo == (uint64_t)product && hi == (uint64_t)(product >> 64);
}

static uint32_t validate_state(const qbl_orthad_local_state_u64 *state) {
    if (state == NULL) {
        return QBL_STATUS_NULL;
    }
    if (state->u == 0 || state->u > state->v) {
        return QBL_STATUS_INVALID_PAIR;
    }
    if (state->domain > QBL_MAX_U64_DOMAIN) {
        return QBL_STATUS_DOMAIN_RANGE;
    }
    const uint64_t phase_positions = UINT64_C(6) << state->domain;
    if (state->local_position >= phase_positions) {
        return QBL_STATUS_INVALID_STATE;
    }
    if (state->axes == NULL || state->axis_count == 0 ||
        state->axis_count > state->axis_capacity ||
        state->axis_count != state->domain + UINT64_C(1) ||
        state->axis_count > QBL_MAX_U64_DOMAIN + UINT64_C(1)) {
        return QBL_STATUS_INVALID_ORTHAD;
    }
    if (state->axis_count > SIZE_MAX / sizeof(qbl_orthad_axis_u128)) {
        return QBL_STATUS_INVALID_ORTHAD;
    }
    const size_t axis_bytes =
        (size_t)state->axis_count * sizeof(qbl_orthad_axis_u128);
    if (ranges_overlap((uintptr_t)state, sizeof(*state),
                       (uintptr_t)state->axes, axis_bytes)) {
        return QBL_STATUS_INVALID_ORTHAD;
    }

    for (uint64_t i = 0; i < state->axis_count; ++i) {
        const qbl_orthad_axis_u128 *axis = &state->axes[i];
        const uint32_t expected = i + UINT64_C(1) == state->axis_count
                                      ? QBL_ORTHAD_AXIS_ACTIVE
                                      : QBL_ORTHAD_AXIS_LATCHED;
        if (axis->flags != expected || axis->phase_quadrant > 3 ||
            !product_nonzero(axis->origin_product_lo,
                             axis->origin_product_hi) ||
            !product_nonzero(axis->current_product_lo,
                             axis->current_product_hi)) {
            return QBL_STATUS_INVALID_ORTHAD;
        }
        if (i + UINT64_C(1) < state->axis_count) {
            const qbl_orthad_axis_u128 *next = &state->axes[i + 1];
            if (axis->current_product_lo != next->origin_product_lo ||
                axis->current_product_hi != next->origin_product_hi) {
                return QBL_STATUS_INVALID_ORTHAD;
            }
        }
    }

    const qbl_orthad_axis_u128 *active =
        &state->axes[state->axis_count - UINT64_C(1)];
    if (active->phase_quadrant !=
            (uint32_t)(state->local_position & UINT64_C(3)) ||
        !product_matches_pair(state->u, state->v,
                              active->current_product_lo,
                              active->current_product_hi)) {
        return QBL_STATUS_INVALID_ORTHAD;
    }
    return QBL_STATUS_OK;
}

uint32_t qbl_snapshot_measure_u64(const qbl_orthad_local_state_u64 *state,
                                  uint64_t *size_out) {
    if (size_out == NULL) {
        return QBL_STATUS_NULL;
    }
    const uint32_t status = validate_state(state);
    if (status != QBL_STATUS_OK) {
        return status;
    }
    if (state->axis_count >
        (UINT64_MAX - QBL_SNAPSHOT_HEADER_SIZE) / QBL_SNAPSHOT_AXIS_SIZE) {
        return QBL_STATUS_OVERFLOW;
    }
    *size_out = QBL_SNAPSHOT_HEADER_SIZE +
                state->axis_count * QBL_SNAPSHOT_AXIS_SIZE;
    return QBL_STATUS_OK;
}

uint32_t qbl_snapshot_write_u64(const qbl_orthad_local_state_u64 *state,
                                uint8_t *buffer, uint64_t capacity,
                                uint64_t *written_out) {
    if (buffer == NULL || written_out == NULL) {
        return QBL_STATUS_NULL;
    }

    uint64_t required = 0;
    const uint32_t status = qbl_snapshot_measure_u64(state, &required);
    if (status != QBL_STATUS_OK) {
        return status;
    }
    if (capacity < required) {
        return QBL_STATUS_SNAPSHOT_BUFFER_SMALL;
    }
    if (required > SIZE_MAX) {
        return QBL_STATUS_OVERFLOW;
    }
    const size_t axis_bytes =
        (size_t)state->axis_count * sizeof(qbl_orthad_axis_u128);
    if (ranges_overlap((uintptr_t)buffer, (size_t)required,
                       (uintptr_t)state, sizeof(*state)) ||
        ranges_overlap((uintptr_t)buffer, (size_t)required,
                       (uintptr_t)state->axes, axis_bytes)) {
        return QBL_STATUS_INVALID_STATE;
    }

    memset(buffer, 0, (size_t)required);
    memcpy(buffer, QBL_SNAPSHOT_MAGIC, QBL_SNAPSHOT_MAGIC_SIZE);
    put_u32_le(buffer + 8, QBL_SNAPSHOT_VERSION_V1);
    put_u32_le(buffer + 12, QBL_SNAPSHOT_HEADER_SIZE);
    put_u64_le(buffer + 16, required);
    put_u32_le(buffer + 24, QBL_SNAPSHOT_AXIS_SIZE);
    put_u32_le(buffer + 28, 0);
    put_u64_le(buffer + 32, state->u);
    put_u64_le(buffer + 40, state->v);
    put_u64_le(buffer + 48, state->domain);
    put_u64_le(buffer + 56, state->local_position);
    put_u64_le(buffer + 64, state->quarter_turns);
    put_u64_le(buffer + 72, state->axis_count);
    put_u64_le(buffer + QBL_SNAPSHOT_CHECKSUM_OFFSET, 0);
    put_u64_le(buffer + 88, 0);

    for (uint64_t i = 0; i < state->axis_count; ++i) {
        uint8_t *out = buffer + QBL_SNAPSHOT_HEADER_SIZE +
                       i * QBL_SNAPSHOT_AXIS_SIZE;
        const qbl_orthad_axis_u128 *axis = &state->axes[i];
        put_u64_le(out + 0, axis->origin_product_lo);
        put_u64_le(out + 8, axis->origin_product_hi);
        put_u64_le(out + 16, axis->current_product_lo);
        put_u64_le(out + 24, axis->current_product_hi);
        put_u32_le(out + 32, axis->phase_quadrant);
        put_u32_le(out + 36, axis->flags);
    }

    put_u64_le(buffer + QBL_SNAPSHOT_CHECKSUM_OFFSET,
               snapshot_crc(buffer, required));
    *written_out = required;
    return QBL_STATUS_OK;
}

uint32_t qbl_snapshot_read_u64(const uint8_t *buffer, uint64_t length,
                               qbl_orthad_local_state_u64 *state) {
    if (buffer == NULL || state == NULL) {
        return QBL_STATUS_NULL;
    }
    if (length < QBL_SNAPSHOT_HEADER_SIZE || length > SIZE_MAX) {
        return QBL_STATUS_INVALID_SNAPSHOT;
    }
    if (ranges_overlap((uintptr_t)buffer, (size_t)length,
                       (uintptr_t)state, sizeof(*state))) {
        return QBL_STATUS_INVALID_STATE;
    }
    if (memcmp(buffer, QBL_SNAPSHOT_MAGIC, QBL_SNAPSHOT_MAGIC_SIZE) != 0) {
        return QBL_STATUS_INVALID_SNAPSHOT;
    }
    if (get_u32_le(buffer + 8) != QBL_SNAPSHOT_VERSION_V1) {
        return QBL_STATUS_SNAPSHOT_VERSION;
    }
    if (get_u32_le(buffer + 12) != QBL_SNAPSHOT_HEADER_SIZE ||
        get_u32_le(buffer + 24) != QBL_SNAPSHOT_AXIS_SIZE ||
        get_u32_le(buffer + 28) != 0 || get_u64_le(buffer + 88) != 0) {
        return QBL_STATUS_INVALID_SNAPSHOT;
    }

    const uint64_t total = get_u64_le(buffer + 16);
    const uint64_t axis_count = get_u64_le(buffer + 72);
    if (axis_count == 0 ||
        axis_count > QBL_MAX_U64_DOMAIN + UINT64_C(1) ||
        axis_count >
            (UINT64_MAX - QBL_SNAPSHOT_HEADER_SIZE) / QBL_SNAPSHOT_AXIS_SIZE ||
        total != QBL_SNAPSHOT_HEADER_SIZE +
                     axis_count * QBL_SNAPSHOT_AXIS_SIZE ||
        total != length) {
        return QBL_STATUS_INVALID_SNAPSHOT;
    }
    if (snapshot_crc(buffer, length) !=
        get_u64_le(buffer + QBL_SNAPSHOT_CHECKSUM_OFFSET)) {
        return QBL_STATUS_SNAPSHOT_CHECKSUM;
    }
    if (state->axes == NULL || state->axis_capacity < axis_count) {
        return QBL_STATUS_SNAPSHOT_AXIS_CAPACITY;
    }

    const size_t axis_bytes =
        (size_t)axis_count * sizeof(qbl_orthad_axis_u128);
    if (ranges_overlap((uintptr_t)buffer, (size_t)length,
                       (uintptr_t)state->axes, axis_bytes) ||
        ranges_overlap((uintptr_t)state, sizeof(*state),
                       (uintptr_t)state->axes, axis_bytes)) {
        return QBL_STATUS_INVALID_STATE;
    }

    qbl_orthad_axis_u128 decoded[QBL_MAX_U64_DOMAIN + 1];
    memset(decoded, 0, sizeof(decoded));
    for (uint64_t i = 0; i < axis_count; ++i) {
        const uint8_t *in = buffer + QBL_SNAPSHOT_HEADER_SIZE +
                            i * QBL_SNAPSHOT_AXIS_SIZE;
        decoded[i].origin_product_lo = get_u64_le(in + 0);
        decoded[i].origin_product_hi = get_u64_le(in + 8);
        decoded[i].current_product_lo = get_u64_le(in + 16);
        decoded[i].current_product_hi = get_u64_le(in + 24);
        decoded[i].phase_quadrant = get_u32_le(in + 32);
        decoded[i].flags = get_u32_le(in + 36);
    }

    qbl_orthad_local_state_u64 candidate = {
        get_u64_le(buffer + 32),
        get_u64_le(buffer + 40),
        get_u64_le(buffer + 48),
        get_u64_le(buffer + 56),
        get_u64_le(buffer + 64),
        decoded,
        axis_count,
        axis_count,
    };
    if (validate_state(&candidate) != QBL_STATUS_OK) {
        return QBL_STATUS_INVALID_SNAPSHOT;
    }

    memcpy(state->axes, decoded, axis_bytes);
    state->u = candidate.u;
    state->v = candidate.v;
    state->domain = candidate.domain;
    state->local_position = candidate.local_position;
    state->quarter_turns = candidate.quarter_turns;
    state->axis_count = axis_count;
    return QBL_STATUS_OK;
}
