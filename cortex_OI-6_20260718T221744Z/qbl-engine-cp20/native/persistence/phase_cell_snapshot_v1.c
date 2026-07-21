#include "phase_cell_snapshot_v1.h"

#include <limits.h>
#include <string.h>

static const uint8_t PCS_MAGIC[8] = {'Q','B','L','C','E','L','1','\0'};

static void put_u16(uint8_t *bytes, size_t offset, uint16_t value) {
    bytes[offset] = (uint8_t)value;
    bytes[offset + 1u] = (uint8_t)(value >> 8u);
}

static void put_u32(uint8_t *bytes, size_t offset, uint32_t value) {
    size_t i;
    for (i = 0u; i < 4u; ++i) bytes[offset + i] = (uint8_t)(value >> (8u * i));
}

static void put_u64(uint8_t *bytes, size_t offset, uint64_t value) {
    size_t i;
    for (i = 0u; i < 8u; ++i) bytes[offset + i] = (uint8_t)(value >> (8u * i));
}

static uint16_t get_u16(const uint8_t *bytes, size_t offset) {
    return (uint16_t)bytes[offset] | ((uint16_t)bytes[offset + 1u] << 8u);
}

static uint32_t get_u32(const uint8_t *bytes, size_t offset) {
    uint32_t value = 0u;
    size_t i;
    for (i = 0u; i < 4u; ++i) value |= (uint32_t)bytes[offset + i] << (8u * i);
    return value;
}

static uint64_t get_u64(const uint8_t *bytes, size_t offset) {
    uint64_t value = 0u;
    size_t i;
    for (i = 0u; i < 8u; ++i) value |= (uint64_t)bytes[offset + i] << (8u * i);
    return value;
}

static int all_zero(const uint64_t *value, size_t count) {
    size_t i;
    for (i = 0u; i < count; ++i) if (value[i] != 0u) return 0;
    return 1;
}

static int compare_wide(const uint64_t *left, const uint64_t *right, size_t count) {
    size_t index = count;
    while (index != 0u) {
        --index;
        if (left[index] < right[index]) return -1;
        if (left[index] > right[index]) return 1;
    }
    return 0;
}

static void multiply_pair(const uint64_t *left, const uint64_t *right, uint64_t *output) {
    size_t i, j;
    memset(output, 0, QBL_WIDE_MAX_PRODUCT_LIMBS * sizeof(uint64_t));
    for (i = 0u; i < QBL_WIDE_MAX_PAIR_LIMBS; ++i) {
        __uint128_t carry = 0u;
        for (j = 0u; j < QBL_WIDE_MAX_PAIR_LIMBS; ++j) {
            size_t index = i + j;
            __uint128_t total = (__uint128_t)output[index]
                + (__uint128_t)left[i] * right[j] + carry;
            output[index] = (uint64_t)total;
            carry = total >> 64u;
        }
        {
            size_t index = i + QBL_WIDE_MAX_PAIR_LIMBS;
            while (carry != 0u && index < QBL_WIDE_MAX_PRODUCT_LIMBS) {
                __uint128_t total = (__uint128_t)output[index] + carry;
                output[index] = (uint64_t)total;
                carry = total >> 64u;
                ++index;
            }
        }
    }
}

static int validate_phase(const pww_phase_v0 *phase) {
    uint64_t product[QBL_WIDE_MAX_PRODUCT_LIMBS];
    uint64_t positions;
    uint32_t i;
    if (phase == NULL || phase->axis_count == 0u || phase->axis_count > PWW_AXIS_STORAGE)
        return 0;
    if (phase->custody.domain > 15u || phase->axis_count != phase->custody.domain + 1u)
        return 0;
    if (all_zero(phase->custody.u, QBL_WIDE_MAX_PAIR_LIMBS)
        || all_zero(phase->custody.v, QBL_WIDE_MAX_PAIR_LIMBS)
        || compare_wide(phase->custody.u, phase->custody.v, QBL_WIDE_MAX_PAIR_LIMBS) > 0)
        return 0;
    positions = UINT64_C(6) << phase->custody.domain;
    if (phase->custody.local_position >= positions) return 0;
    multiply_pair(phase->custody.u, phase->custody.v, product);
    for (i = 0u; i < phase->axis_count; ++i) {
        const pww_axis_v0 *axis = &phase->axes[i];
        uint32_t expected = (i + 1u == phase->axis_count) ? PWW_AXIS_ACTIVE : PWW_AXIS_LATCHED;
        if (axis->flags != expected || axis->phase_quadrant > 3u
            || all_zero(axis->origin_product, QBL_WIDE_MAX_PRODUCT_LIMBS)
            || all_zero(axis->current_product, QBL_WIDE_MAX_PRODUCT_LIMBS)) return 0;
        if (i + 1u < phase->axis_count
            && memcmp(axis->current_product, phase->axes[i + 1u].origin_product,
                      sizeof(axis->current_product)) != 0) return 0;
    }
    if (phase->axes[phase->axis_count - 1u].phase_quadrant
            != (uint32_t)(phase->custody.local_position & 3u)
        || memcmp(phase->axes[phase->axis_count - 1u].current_product,
                  product, sizeof(product)) != 0) return 0;
    for (i = phase->axis_count; i < PWW_AXIS_STORAGE; ++i) {
        static const pww_axis_v0 zero_axis = {{0u},{0u},0u,0u};
        if (memcmp(&phase->axes[i], &zero_axis, sizeof(zero_axis)) != 0) return 0;
    }
    return 1;
}

static int validate_world(const wc_world_v0 *world) {
    uint32_t count = 0u;
    uint64_t max_key = 0u;
    size_t i, j;
    if (world == NULL || world->next_object_key == 0u || (world->zone_key >> 63u) != 0u)
        return 0;
    for (i = 0u; i < WC_CP7_OBJECT_CAPACITY; ++i) {
        if (world->generation[i] == 0u) return 0;
        if (world->alive[i] == 0u) {
            if (world->object_key[i] != 0u || world->kind[i] != 0u || world->flags[i] != 0u
                || world->surface_site[i] != WC_NON_SPATIAL_SITE
                || world->next_in_site[i] != UINT32_MAX
                || world->pos_x[i] != 0 || world->pos_y[i] != 0 || world->pos_z[i] != 0
                || world->vel_x[i] != 0 || world->vel_y[i] != 0 || world->vel_z[i] != 0
                || world->orientation[i] != 0u || world->actor_health[i] != 0u
                || world->item_type[i] != 0u || world->item_stack[i] != 0u) return 0;
            continue;
        }
        if (world->alive[i] != 1u || world->object_key[i] == 0u
            || world->object_key[i] >= world->next_object_key
            || (world->kind[i] != WC_KIND_ACTOR && world->kind[i] != WC_KIND_ITEM)
            || world->next_in_site[i] != UINT32_MAX
            || (world->surface_site[i] != WC_NON_SPATIAL_SITE && world->surface_site[i] >= 1024u)
            || world->pos_x[i] < 0 || world->pos_x[i] >= (32 << 16)
            || world->pos_y[i] < 0 || world->pos_y[i] >= (32 << 16)
            || world->pos_z[i] < 0 || world->pos_z[i] >= (32 << 16)) return 0;
        if (world->kind[i] == WC_KIND_ACTOR) {
            if (world->item_type[i] != 0u || world->item_stack[i] != 0u) return 0;
        } else if (world->actor_health[i] != 0u) return 0;
        for (j = 0u; j < i; ++j) {
            if (world->alive[j] && world->object_key[j] == world->object_key[i]) return 0;
        }
        ++count;
        if (world->object_key[i] > max_key) max_key = world->object_key[i];
    }
    return count == world->object_count && max_key < world->next_object_key;
}

static int validate_cell(const pww_cell_v0 *cell) {
    return cell != NULL && validate_phase(&cell->phase) && validate_world(&cell->world);
}

uint64_t pcs_crc64_ecma(const uint8_t *bytes, size_t length) {
    uint64_t crc = 0u;
    size_t i, bit;
    if (bytes == NULL && length != 0u) return 0u;
    for (i = 0u; i < length; ++i) {
        uint8_t value = (i >= PCS_CHECKSUM_OFFSET && i < PCS_CHECKSUM_OFFSET + 8u) ? 0u : bytes[i];
        crc ^= (uint64_t)value << 56u;
        for (bit = 0u; bit < 8u; ++bit) {
            crc = (crc & UINT64_C(0x8000000000000000))
                ? (crc << 1u) ^ UINT64_C(0x42F0E1EBA9EA3693)
                : crc << 1u;
        }
    }
    return crc;
}

size_t pcs_snapshot_size_v1(const pww_cell_v0 *cell) {
    if (!validate_cell(cell)) return 0u;
    return PCS_V1_HEADER_SIZE
        + (size_t)cell->phase.axis_count * PCS_V1_AXIS_RECORD_SIZE
        + PCS_V1_WORLD_HEADER_SIZE
        + WC_CP7_OBJECT_CAPACITY * PCS_V1_OBJECT_RECORD_SIZE;
}

static pcs_receipt_v1 make_receipt(uint32_t status) {
    pcs_receipt_v1 receipt;
    memset(&receipt, 0, sizeof(receipt));
    receipt.status = status;
    receipt.snapshot_version = PCS_V1_VERSION;
    return receipt;
}

uint32_t pcs_snapshot_encode_v1(const pww_cell_v0 *cell,
                                uint8_t *output,
                                size_t output_capacity,
                                pcs_receipt_v1 *receipt) {
    size_t size, axis_offset, world_offset, i, j;
    uint64_t checksum;
    pcs_receipt_v1 local = make_receipt(PCS_STATUS_INVALID_CELL);
    if (receipt == NULL) return PCS_STATUS_NULL;
    *receipt = local;
    if (cell == NULL || output == NULL) { receipt->status = PCS_STATUS_NULL; return receipt->status; }
    size = pcs_snapshot_size_v1(cell);
    if (size == 0u) return receipt->status;
    if (output_capacity < size) { receipt->status = PCS_STATUS_BUFFER_SMALL; return receipt->status; }
    memset(output, 0, size);
    memcpy(output, PCS_MAGIC, sizeof(PCS_MAGIC));
    put_u32(output, 8u, PCS_V1_VERSION);
    put_u32(output, 12u, PCS_V1_HEADER_SIZE);
    put_u64(output, 16u, (uint64_t)size);
    put_u32(output, 24u, PCS_V1_AXIS_RECORD_SIZE);
    put_u32(output, 28u, PCS_V1_OBJECT_RECORD_SIZE);
    put_u32(output, 32u, cell->phase.axis_count);
    put_u32(output, 36u, WC_CP7_OBJECT_CAPACITY);
    put_u64(output, 40u, 0u);
    put_u64(output, 48u, PCS_V1_FLAG_WORDLESS);
    for (i = 0u; i < QBL_WIDE_MAX_PAIR_LIMBS; ++i) put_u64(output, 56u + 8u * i, cell->phase.custody.u[i]);
    for (i = 0u; i < QBL_WIDE_MAX_PAIR_LIMBS; ++i) put_u64(output, 88u + 8u * i, cell->phase.custody.v[i]);
    put_u64(output, 120u, cell->phase.custody.domain);
    put_u64(output, 128u, cell->phase.custody.local_position);
    put_u64(output, 136u, cell->phase.custody.quarter_turns);
    world_offset = PCS_V1_HEADER_SIZE + (size_t)cell->phase.axis_count * PCS_V1_AXIS_RECORD_SIZE;
    put_u64(output, 144u, (uint64_t)world_offset);

    axis_offset = PCS_V1_HEADER_SIZE;
    for (i = 0u; i < cell->phase.axis_count; ++i) {
        size_t offset = axis_offset + i * PCS_V1_AXIS_RECORD_SIZE;
        for (j = 0u; j < QBL_WIDE_MAX_PRODUCT_LIMBS; ++j)
            put_u64(output, offset + 8u * j, cell->phase.axes[i].origin_product[j]);
        for (j = 0u; j < QBL_WIDE_MAX_PRODUCT_LIMBS; ++j)
            put_u64(output, offset + 64u + 8u * j, cell->phase.axes[i].current_product[j]);
        put_u32(output, offset + 128u, cell->phase.axes[i].phase_quadrant);
        put_u32(output, offset + 132u, cell->phase.axes[i].flags);
    }

    put_u64(output, world_offset + 0u, cell->world.accepted_transition_id);
    put_u64(output, world_offset + 8u, cell->world.next_object_key);
    put_u64(output, world_offset + 16u, cell->world.zone_key);
    put_u32(output, world_offset + 24u, 0u);
    put_u32(output, world_offset + 28u, 0u);
    put_u32(output, world_offset + 32u, 0u);
    put_u32(output, world_offset + 36u, 1u);
    put_u32(output, world_offset + 40u, cell->world.object_count);
    put_u32(output, world_offset + 44u, 0u);
    put_u32(output, world_offset + 48u, 0u);

    for (i = 0u; i < WC_CP7_OBJECT_CAPACITY; ++i) {
        size_t offset = world_offset + PCS_V1_WORLD_HEADER_SIZE + i * PCS_V1_OBJECT_RECORD_SIZE;
        output[offset] = cell->world.alive[i];
        put_u32(output, offset + 4u, cell->world.generation[i]);
        put_u64(output, offset + 8u, cell->world.object_key[i]);
        put_u16(output, offset + 16u, cell->world.kind[i]);
        put_u16(output, offset + 18u, cell->world.flags[i]);
        put_u16(output, offset + 20u, cell->world.surface_site[i]);
        put_u32(output, offset + 24u, cell->world.next_in_site[i]);
        put_u32(output, offset + 32u, (uint32_t)cell->world.pos_x[i]);
        put_u32(output, offset + 36u, (uint32_t)cell->world.pos_y[i]);
        put_u32(output, offset + 40u, (uint32_t)cell->world.pos_z[i]);
        put_u32(output, offset + 44u, (uint32_t)cell->world.vel_x[i]);
        put_u32(output, offset + 48u, (uint32_t)cell->world.vel_y[i]);
        put_u32(output, offset + 52u, (uint32_t)cell->world.vel_z[i]);
        put_u16(output, offset + 56u, cell->world.orientation[i]);
        put_u16(output, offset + 58u, cell->world.actor_health[i]);
        put_u16(output, offset + 60u, cell->world.item_type[i]);
        put_u16(output, offset + 62u, cell->world.item_stack[i]);
    }

    checksum = pcs_crc64_ecma(output, size);
    put_u64(output, PCS_CHECKSUM_OFFSET, checksum);
    receipt->status = PCS_STATUS_OK;
    receipt->snapshot_bytes = size;
    receipt->source_zone_key = cell->world.zone_key;
    receipt->source_local_commit_id = cell->world.accepted_transition_id;
    receipt->phase_fingerprint = pww_phase_fingerprint(&cell->phase);
    receipt->world_fingerprint = wc_world_fingerprint(&cell->world);
    return PCS_STATUS_OK;
}

uint32_t pcs_snapshot_decode_v1(const uint8_t *bytes,
                                size_t length,
                                pww_cell_v0 *destination,
                                pcs_receipt_v1 *receipt) {
    pww_cell_v0 candidate;
    pcs_receipt_v1 local = make_receipt(PCS_STATUS_INVALID_SNAPSHOT);
    uint32_t version, axis_count, object_capacity;
    uint64_t total_size, world_offset, expected_checksum;
    size_t i, j;
    if (receipt == NULL) return PCS_STATUS_NULL;
    *receipt = local;
    if (bytes == NULL || destination == NULL) { receipt->status = PCS_STATUS_NULL; return receipt->status; }
    if (length < PCS_V1_HEADER_SIZE || length > PCS_V1_MAX_SIZE
        || memcmp(bytes, PCS_MAGIC, sizeof(PCS_MAGIC)) != 0) return receipt->status;
    version = get_u32(bytes, 8u);
    if (version != PCS_V1_VERSION) { receipt->status = PCS_STATUS_UNSUPPORTED_VERSION; return receipt->status; }
    total_size = get_u64(bytes, 16u);
    axis_count = get_u32(bytes, 32u);
    object_capacity = get_u32(bytes, 36u);
    world_offset = get_u64(bytes, 144u);
    if (get_u32(bytes, 12u) != PCS_V1_HEADER_SIZE
        || get_u32(bytes, 24u) != PCS_V1_AXIS_RECORD_SIZE
        || get_u32(bytes, 28u) != PCS_V1_OBJECT_RECORD_SIZE
        || axis_count == 0u || axis_count > PWW_AXIS_STORAGE
        || object_capacity != WC_CP7_OBJECT_CAPACITY
        || get_u64(bytes, 48u) != PCS_V1_FLAG_WORDLESS
        || get_u64(bytes, 152u) != 0u
        || total_size != length
        || world_offset != PCS_V1_HEADER_SIZE + (uint64_t)axis_count * PCS_V1_AXIS_RECORD_SIZE
        || total_size != world_offset + PCS_V1_WORLD_HEADER_SIZE
            + (uint64_t)WC_CP7_OBJECT_CAPACITY * PCS_V1_OBJECT_RECORD_SIZE) return receipt->status;
    expected_checksum = get_u64(bytes, PCS_CHECKSUM_OFFSET);
    if (pcs_crc64_ecma(bytes, length) != expected_checksum) {
        receipt->status = PCS_STATUS_CHECKSUM;
        return receipt->status;
    }

    memset(&candidate, 0, sizeof(candidate));
    candidate.phase.pair_limb_limit = QBL_WIDE_MAX_PAIR_LIMBS;
    candidate.phase.axis_count = axis_count;
    for (i = 0u; i < QBL_WIDE_MAX_PAIR_LIMBS; ++i) candidate.phase.custody.u[i] = get_u64(bytes, 56u + 8u * i);
    for (i = 0u; i < QBL_WIDE_MAX_PAIR_LIMBS; ++i) candidate.phase.custody.v[i] = get_u64(bytes, 88u + 8u * i);
    candidate.phase.custody.domain = get_u64(bytes, 120u);
    candidate.phase.custody.local_position = get_u64(bytes, 128u);
    candidate.phase.custody.quarter_turns = get_u64(bytes, 136u);
    for (i = 0u; i < axis_count; ++i) {
        size_t offset = PCS_V1_HEADER_SIZE + i * PCS_V1_AXIS_RECORD_SIZE;
        for (j = 0u; j < QBL_WIDE_MAX_PRODUCT_LIMBS; ++j)
            candidate.phase.axes[i].origin_product[j] = get_u64(bytes, offset + 8u * j);
        for (j = 0u; j < QBL_WIDE_MAX_PRODUCT_LIMBS; ++j)
            candidate.phase.axes[i].current_product[j] = get_u64(bytes, offset + 64u + 8u * j);
        candidate.phase.axes[i].phase_quadrant = get_u32(bytes, offset + 128u);
        candidate.phase.axes[i].flags = get_u32(bytes, offset + 132u);
    }

    wc_world_init(&candidate.world, get_u64(bytes, world_offset + 16u));
    candidate.world.accepted_transition_id = get_u64(bytes, world_offset + 0u);
    candidate.world.next_object_key = get_u64(bytes, world_offset + 8u);
    if (get_u32(bytes, world_offset + 24u) != 0u
        || get_u32(bytes, world_offset + 28u) != 0u
        || get_u32(bytes, world_offset + 32u) != 0u
        || get_u32(bytes, world_offset + 36u) != 1u
        || get_u32(bytes, world_offset + 44u) != 0u
        || get_u32(bytes, world_offset + 48u) != 0u
        || get_u64(bytes, world_offset + 56u) != 0u) return receipt->status;
    candidate.world.object_count = get_u32(bytes, world_offset + 40u);
    for (i = 0u; i < WC_CP7_OBJECT_CAPACITY; ++i) {
        size_t offset = (size_t)world_offset + PCS_V1_WORLD_HEADER_SIZE + i * PCS_V1_OBJECT_RECORD_SIZE;
        if (bytes[offset + 1u] != 0u || bytes[offset + 2u] != 0u || bytes[offset + 3u] != 0u
            || get_u16(bytes, offset + 22u) != 0u || get_u32(bytes, offset + 28u) != 0u)
            return receipt->status;
        candidate.world.alive[i] = bytes[offset];
        candidate.world.generation[i] = get_u32(bytes, offset + 4u);
        candidate.world.object_key[i] = get_u64(bytes, offset + 8u);
        candidate.world.kind[i] = get_u16(bytes, offset + 16u);
        candidate.world.flags[i] = get_u16(bytes, offset + 18u);
        candidate.world.surface_site[i] = get_u16(bytes, offset + 20u);
        candidate.world.next_in_site[i] = get_u32(bytes, offset + 24u);
        candidate.world.pos_x[i] = (int32_t)get_u32(bytes, offset + 32u);
        candidate.world.pos_y[i] = (int32_t)get_u32(bytes, offset + 36u);
        candidate.world.pos_z[i] = (int32_t)get_u32(bytes, offset + 40u);
        candidate.world.vel_x[i] = (int32_t)get_u32(bytes, offset + 44u);
        candidate.world.vel_y[i] = (int32_t)get_u32(bytes, offset + 48u);
        candidate.world.vel_z[i] = (int32_t)get_u32(bytes, offset + 52u);
        candidate.world.orientation[i] = get_u16(bytes, offset + 56u);
        candidate.world.actor_health[i] = get_u16(bytes, offset + 58u);
        candidate.world.item_type[i] = get_u16(bytes, offset + 60u);
        candidate.world.item_stack[i] = get_u16(bytes, offset + 62u);
    }
    if (!validate_cell(&candidate)) return receipt->status;

    *destination = candidate;
    receipt->status = PCS_STATUS_OK;
    receipt->snapshot_bytes = length;
    receipt->source_zone_key = candidate.world.zone_key;
    receipt->source_local_commit_id = candidate.world.accepted_transition_id;
    receipt->phase_fingerprint = pww_phase_fingerprint(&candidate.phase);
    receipt->world_fingerprint = wc_world_fingerprint(&candidate.world);
    return PCS_STATUS_OK;
}
