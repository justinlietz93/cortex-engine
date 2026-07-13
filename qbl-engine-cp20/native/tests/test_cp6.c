#include "qbl_abi.h"

#include <assert.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define AXIS_CAPACITY 64
#define SNAPSHOT_CAPACITY 4096

typedef struct fixture {
    qbl_orthad_local_state_u64 state;
    qbl_orthad_axis_u128 axes[AXIS_CAPACITY];
} fixture;

typedef struct state_image {
    uint64_t u;
    uint64_t v;
    uint64_t domain;
    uint64_t local_position;
    uint64_t quarter_turns;
    uint64_t axis_capacity;
    uint64_t axis_count;
    qbl_orthad_axis_u128 axes[AXIS_CAPACITY];
} state_image;

static void fixture_init(fixture *value, uint64_t capacity) {
    memset(value, 0, sizeof(*value));
    value->state.u = 1;
    value->state.v = 1;
    value->state.axes = value->axes;
    value->state.axis_capacity = capacity;
    value->state.axis_count = 1;
    value->axes[0].origin_product_lo = 1;
    value->axes[0].current_product_lo = 1;
    value->axes[0].flags = QBL_ORTHAD_AXIS_ACTIVE;
}

static void fixture_steps(fixture *value, uint64_t count) {
    for (uint64_t i = 0; i < count; ++i) {
        qbl_transition_u64 receipt;
        memset(&receipt, 0, sizeof(receipt));
        const uint32_t status =
            qbl_step_orthad_local_u64(&value->state, &receipt);
        assert(status == QBL_STATUS_OK);
        memset(&receipt, 0, sizeof(receipt));
    }
}

static state_image image_of(const fixture *value) {
    state_image image;
    memset(&image, 0, sizeof(image));
    image.u = value->state.u;
    image.v = value->state.v;
    image.domain = value->state.domain;
    image.local_position = value->state.local_position;
    image.quarter_turns = value->state.quarter_turns;
    image.axis_capacity = value->state.axis_capacity;
    image.axis_count = value->state.axis_count;
    memcpy(image.axes, value->axes, sizeof(image.axes));
    return image;
}

static int fixture_equals(const fixture *left, const fixture *right) {
    if (left->state.u != right->state.u ||
        left->state.v != right->state.v ||
        left->state.domain != right->state.domain ||
        left->state.local_position != right->state.local_position ||
        left->state.quarter_turns != right->state.quarter_turns ||
        left->state.axis_count != right->state.axis_count) {
        return 0;
    }
    return memcmp(left->axes, right->axes,
                  (size_t)left->state.axis_count * sizeof(left->axes[0])) == 0;
}

static int image_equals(const fixture *value, const state_image *image) {
    return value->state.u == image->u &&
           value->state.v == image->v &&
           value->state.domain == image->domain &&
           value->state.local_position == image->local_position &&
           value->state.quarter_turns == image->quarter_turns &&
           value->state.axis_capacity == image->axis_capacity &&
           value->state.axis_count == image->axis_count &&
           memcmp(value->axes, image->axes, sizeof(image->axes)) == 0;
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

static uint64_t get_u64_le(const uint8_t *p) {
    uint64_t value = 0;
    for (unsigned i = 0; i < 8; ++i) {
        value |= (uint64_t)p[i] << (i * 8);
    }
    return value;
}

static void refresh_checksum(uint8_t *bytes, uint64_t length) {
    put_u64_le(bytes + QBL_SNAPSHOT_CHECKSUM_OFFSET, 0);
    put_u64_le(bytes + QBL_SNAPSHOT_CHECKSUM_OFFSET,
               qbl_snapshot_crc64_ecma(bytes, length));
}

static uint64_t write_snapshot(const fixture *value, uint8_t *bytes) {
    uint64_t measured = UINT64_C(0xAAAAAAAAAAAAAAAA);
    assert(qbl_snapshot_measure_u64(&value->state, &measured) ==
           QBL_STATUS_OK);
    uint64_t written = UINT64_C(0xBBBBBBBBBBBBBBBB);
    assert(qbl_snapshot_write_u64(&value->state, bytes,
                                  SNAPSHOT_CAPACITY, &written) ==
           QBL_STATUS_OK);
    assert(written == measured);
    return written;
}

static void test_crc_vector(void) {
    static const uint8_t vector[] = "123456789";
    assert(qbl_snapshot_crc64_ecma(vector, 9) ==
           UINT64_C(0x6C40DF5F0B497347));
}

static void test_canonical_sizes_and_roundtrip(void) {
    fixture source;
    fixture_init(&source, AXIS_CAPACITY);
    uint8_t first[SNAPSHOT_CAPACITY];
    uint8_t second[SNAPSHOT_CAPACITY];
    uint64_t cases = 0;

    for (uint64_t prefix = 0; prefix <= 80; ++prefix) {
        memset(first, 0xA5, sizeof(first));
        memset(second, 0x5A, sizeof(second));
        const uint64_t first_size = write_snapshot(&source, first);
        const uint64_t second_size = write_snapshot(&source, second);
        assert(first_size == second_size);
        assert(memcmp(first, second, (size_t)first_size) == 0);
        assert(first_size == QBL_SNAPSHOT_HEADER_SIZE +
                                 source.state.axis_count *
                                     QBL_SNAPSHOT_AXIS_SIZE);
        assert(memcmp(first, "QBLSNP01", 8) == 0);
        assert(get_u64_le(first + 16) == first_size);
        assert(get_u64_le(first + 72) == source.state.axis_count);

        fixture restored;
        fixture_init(&restored, AXIS_CAPACITY);
        memset(restored.axes + 1, 0xCC,
               sizeof(restored.axes) - sizeof(restored.axes[0]));
        assert(qbl_snapshot_read_u64(first, first_size, &restored.state) ==
               QBL_STATUS_OK);
        assert(fixture_equals(&source, &restored));
        ++cases;

        if (prefix != 80) {
            fixture_steps(&source, 1);
        }
    }

    fixture at_15;
    fixture_init(&at_15, AXIS_CAPACITY);
    fixture_steps(&at_15, 15);
    assert(write_snapshot(&at_15, first) == 176);

    fixture at_45;
    fixture_init(&at_45, AXIS_CAPACITY);
    fixture_steps(&at_45, 45);
    assert(write_snapshot(&at_45, first) == 216);

    printf("CP6 deterministic native snapshot prefixes: %" PRIu64 "\n", cases);
    printf("CP6 canonical sizes: transition15=176 transition45=216 bytes\n");
}

static void test_destroy_restore_continue(void) {
    fixture baseline;
    fixture_init(&baseline, AXIS_CAPACITY);
    fixture_steps(&baseline, 64);

    fixture source;
    fixture_init(&source, AXIS_CAPACITY);
    fixture_steps(&source, 45);

    uint8_t bytes[SNAPSHOT_CAPACITY];
    const uint64_t length = write_snapshot(&source, bytes);
    memset(&source, 0xDD, sizeof(source));

    fixture restored;
    fixture_init(&restored, AXIS_CAPACITY);
    memset(restored.axes, 0xEE, sizeof(restored.axes));
    restored.state.axes = restored.axes;
    restored.state.axis_capacity = AXIS_CAPACITY;
    restored.state.axis_count = 1;
    assert(qbl_snapshot_read_u64(bytes, length, &restored.state) ==
           QBL_STATUS_OK);
    fixture_steps(&restored, 19);
    assert(fixture_equals(&baseline, &restored));

    printf("CP6 destroy/load continuation: transition45 + 19 == transition64\n");
}

static void test_failure_atomicity(void) {
    fixture source;
    fixture_init(&source, AXIS_CAPACITY);
    fixture_steps(&source, 45);

    uint8_t canonical[SNAPSHOT_CAPACITY];
    const uint64_t length = write_snapshot(&source, canonical);

    uint8_t too_small[SNAPSHOT_CAPACITY];
    memset(too_small, 0x77, sizeof(too_small));
    uint8_t too_small_before[SNAPSHOT_CAPACITY];
    memcpy(too_small_before, too_small, sizeof(too_small));
    uint64_t written = UINT64_C(0x1122334455667788);
    assert(qbl_snapshot_write_u64(&source.state, too_small, length - 1,
                                  &written) ==
           QBL_STATUS_SNAPSHOT_BUFFER_SMALL);
    assert(written == UINT64_C(0x1122334455667788));
    assert(memcmp(too_small, too_small_before, sizeof(too_small)) == 0);

    fixture overlap;
    fixture_init(&overlap, AXIS_CAPACITY);
    fixture_steps(&overlap, 15);
    const state_image overlap_before = image_of(&overlap);
    written = UINT64_C(0x8877665544332211);
    assert(qbl_snapshot_write_u64(&overlap.state,
                                  (uint8_t *)overlap.axes,
                                  sizeof(overlap.axes), &written) ==
           QBL_STATUS_INVALID_STATE);
    assert(written == UINT64_C(0x8877665544332211));
    assert(image_equals(&overlap, &overlap_before));

    for (uint64_t index = 0; index < length; ++index) {
        uint8_t corrupted[SNAPSHOT_CAPACITY];
        memcpy(corrupted, canonical, (size_t)length);
        corrupted[index] ^= 1;
        fixture target;
        fixture_init(&target, AXIS_CAPACITY);
        fixture_steps(&target, 15);
        const state_image before = image_of(&target);
        assert(qbl_snapshot_read_u64(corrupted, length, &target.state) !=
               QBL_STATUS_OK);
        assert(image_equals(&target, &before));
    }

    for (uint64_t truncated = 0; truncated < length; ++truncated) {
        fixture target;
        fixture_init(&target, AXIS_CAPACITY);
        fixture_steps(&target, 15);
        const state_image before = image_of(&target);
        assert(qbl_snapshot_read_u64(canonical, truncated, &target.state) !=
               QBL_STATUS_OK);
        assert(image_equals(&target, &before));
    }

    fixture small_target;
    fixture_init(&small_target, 2);
    const state_image small_before = image_of(&small_target);
    assert(qbl_snapshot_read_u64(canonical, length, &small_target.state) ==
           QBL_STATUS_SNAPSHOT_AXIS_CAPACITY);
    assert(image_equals(&small_target, &small_before));

    printf("CP6 corruption/truncation/failure atomicity: PASS\n");
}

static void test_semantic_corruption_with_valid_checksum(void) {
    fixture source;
    fixture_init(&source, AXIS_CAPACITY);
    fixture_steps(&source, 45);
    uint8_t canonical[SNAPSHOT_CAPACITY];
    const uint64_t length = write_snapshot(&source, canonical);

    const uint64_t active = QBL_SNAPSHOT_HEADER_SIZE +
                            (source.state.axis_count - 1) *
                                QBL_SNAPSHOT_AXIS_SIZE;

    uint8_t invalid_phase[SNAPSHOT_CAPACITY];
    memcpy(invalid_phase, canonical, (size_t)length);
    put_u32_le(invalid_phase + active + 32, 9);
    refresh_checksum(invalid_phase, length);

    uint8_t invalid_product[SNAPSHOT_CAPACITY];
    memcpy(invalid_product, canonical, (size_t)length);
    invalid_product[active + 16] ^= 1;
    refresh_checksum(invalid_product, length);

    uint8_t invalid_reserved[SNAPSHOT_CAPACITY];
    memcpy(invalid_reserved, canonical, (size_t)length);
    put_u32_le(invalid_reserved + 28, 1);
    refresh_checksum(invalid_reserved, length);

    const uint8_t *cases[] = {
        invalid_phase,
        invalid_product,
        invalid_reserved,
    };
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
        fixture target;
        fixture_init(&target, AXIS_CAPACITY);
        const state_image before = image_of(&target);
        assert(qbl_snapshot_read_u64(cases[i], length, &target.state) ==
               QBL_STATUS_INVALID_SNAPSHOT);
        assert(image_equals(&target, &before));
    }
}

int main(void) {
    test_crc_vector();
    test_canonical_sizes_and_roundtrip();
    test_destroy_restore_continue();
    test_failure_atomicity();
    test_semantic_corruption_with_valid_checksum();
    puts("PASS CP6 canonical wordless snapshot and restoration");
    return 0;
}
