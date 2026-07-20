#include "qbl_abi.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(condition, ...)                                                \
    do {                                                                     \
        if (!(condition)) {                                                  \
            fprintf(stderr, "FAIL %s:%d: ", __FILE__, __LINE__);           \
            fprintf(stderr, __VA_ARGS__);                                    \
            fputc('\n', stderr);                                             \
            return 1;                                                        \
        }                                                                    \
    } while (0)

static int state_fields_equal(const qbl_retained_state_u64 *a,
                              const qbl_retained_state_u64 *b) {
    return a->u == b->u && a->v == b->v && a->domain == b->domain &&
           a->local_position == b->local_position &&
           a->quarter_turns == b->quarter_turns &&
           a->word_capacity == b->word_capacity &&
           a->word_length == b->word_length;
}

static int transition_equal(const qbl_transition_u64 *a,
                            const qbl_transition_u64 *b) {
    return memcmp(a, b, sizeof(*a)) == 0;
}

static char primitive_letter(uint32_t primitive) {
    switch (primitive) {
    case QBL_PRIMITIVE_B:
        return 'B';
    case QBL_PRIMITIVE_Q:
        return 'Q';
    case QBL_PRIMITIVE_L:
        return 'L';
    default:
        return '?';
    }
}

static int decode_word(const uint8_t *bytes, uint64_t length, char *out) {
    for (uint64_t i = 0; i < length; ++i) {
        uint32_t primitive = 0;
        if (qbl_word_get_u2(bytes, length, i, &primitive) != QBL_STATUS_OK) {
            return 0;
        }
        out[i] = primitive_letter(primitive);
    }
    out[length] = '\0';
    return 1;
}

static int test_abi(void) {
    CHECK(qbl_kernel_retained_state_size() == sizeof(qbl_retained_state_u64),
          "retained size mismatch");
    CHECK(qbl_kernel_retained_state_align() ==
              _Alignof(qbl_retained_state_u64),
          "retained alignment mismatch");
    CHECK(qbl_kernel_retained_state_u_offset() ==
              offsetof(qbl_retained_state_u64, u),
          "u offset mismatch");
    CHECK(qbl_kernel_retained_state_v_offset() ==
              offsetof(qbl_retained_state_u64, v),
          "v offset mismatch");
    CHECK(qbl_kernel_retained_state_domain_offset() ==
              offsetof(qbl_retained_state_u64, domain),
          "domain offset mismatch");
    CHECK(qbl_kernel_retained_state_local_position_offset() ==
              offsetof(qbl_retained_state_u64, local_position),
          "local position offset mismatch");
    CHECK(qbl_kernel_retained_state_quarter_turns_offset() ==
              offsetof(qbl_retained_state_u64, quarter_turns),
          "quarter turns offset mismatch");
    CHECK(qbl_kernel_retained_state_word_bytes_offset() ==
              offsetof(qbl_retained_state_u64, word_bytes),
          "word bytes offset mismatch");
    CHECK(qbl_kernel_retained_state_word_capacity_offset() ==
              offsetof(qbl_retained_state_u64, word_capacity),
          "word capacity offset mismatch");
    CHECK(qbl_kernel_retained_state_word_length_offset() ==
              offsetof(qbl_retained_state_u64, word_length),
          "word length offset mismatch");
    return 0;
}

static int test_first_domain_word(void) {
    static const uint8_t expected[] = {0x69, 0x65, 0x96, 0x35};
    uint8_t bytes[8] = {0};
    qbl_retained_state_u64 state = {1, 1, 0, 0, 0, bytes, 32, 0};
    qbl_transition_u64 receipt;
    char word[17];

    for (uint64_t i = 0; i < 15; ++i) {
        CHECK(qbl_step_record_u64(&state, &receipt) == QBL_STATUS_OK,
              "record step failed at transition %" PRIu64, i + 1);
        CHECK(state.word_length == i + 1,
              "word length mismatch at transition %" PRIu64, i + 1);
    }
    CHECK(decode_word(bytes, state.word_length, word), "decode failed");
    CHECK(strcmp(word, "BQQBBBQBQBBQBBL") == 0,
          "canonical word mismatch: %s", word);
    CHECK(memcmp(bytes, expected, sizeof(expected)) == 0,
          "canonical packed bytes mismatch");
    CHECK(state.domain == 1 && state.local_position == 0 &&
              state.u == 55 && state.v == 89 && state.quarter_turns == 5,
          "canonical state mismatch after first L");
    puts("CP4 canonical packed word: 69 65 96 35 (15 primitives)");
    return 0;
}

static int test_four_slot_boundaries(void) {
    uint8_t bytes[2] = {0};
    qbl_retained_state_u64 state = {1, 1, 0, 0, 0, bytes, 8, 0};
    qbl_transition_u64 receipt;
    static const uint8_t expected_after[] = {0x69, 0x01};

    for (uint64_t i = 0; i < 5; ++i) {
        CHECK(qbl_step_record_u64(&state, &receipt) == QBL_STATUS_OK,
              "boundary step failed at %" PRIu64, i + 1);
    }
    CHECK(memcmp(bytes, expected_after, sizeof(expected_after)) == 0,
          "two-byte boundary encoding mismatch: %02x %02x", bytes[0],
          bytes[1]);
    return 0;
}

static int test_failure_atomicity(void) {
    uint8_t bytes[4] = {0x69, 0xaa, 0x55, 0xcc};
    uint8_t before_bytes[sizeof(bytes)];
    qbl_transition_u64 receipt;
    memset(&receipt, 0xa5, sizeof(receipt));
    qbl_transition_u64 before_receipt = receipt;

    qbl_retained_state_u64 full = {1, 1, 0, 0, 0, bytes, 4, 4};
    qbl_retained_state_u64 before = full;
    memcpy(before_bytes, bytes, sizeof(bytes));
    CHECK(qbl_step_record_u64(&full, &receipt) == QBL_STATUS_WORD_FULL,
          "full word did not return WORD_FULL");
    CHECK(state_fields_equal(&full, &before), "full failure changed state");
    CHECK(memcmp(bytes, before_bytes, sizeof(bytes)) == 0,
          "full failure changed word");
    CHECK(transition_equal(&receipt, &before_receipt),
          "full failure changed receipt");

    uint8_t dirty_bytes[2] = {0x01, 0};
    qbl_retained_state_u64 dirty = {1, 1, 0, 0, 0, dirty_bytes, 8, 0};
    before = dirty;
    memcpy(before_bytes, dirty_bytes, sizeof(dirty_bytes));
    memset(&receipt, 0xa5, sizeof(receipt));
    before_receipt = receipt;
    CHECK(qbl_step_record_u64(&dirty, &receipt) == QBL_STATUS_INVALID_WORD,
          "dirty slot did not return INVALID_WORD");
    CHECK(state_fields_equal(&dirty, &before), "dirty failure changed state");
    CHECK(memcmp(dirty_bytes, before_bytes, sizeof(dirty_bytes)) == 0,
          "dirty failure changed word");
    CHECK(transition_equal(&receipt, &before_receipt),
          "dirty failure changed receipt");

    uint8_t invalid_bytes[2] = {0};
    qbl_retained_state_u64 invalid = {0, 1, 0, 0, 0, invalid_bytes, 8, 0};
    before = invalid;
    memcpy(before_bytes, invalid_bytes, sizeof(invalid_bytes));
    memset(&receipt, 0xa5, sizeof(receipt));
    before_receipt = receipt;
    CHECK(qbl_step_record_u64(&invalid, &receipt) == QBL_STATUS_INVALID_PAIR,
          "invalid pair status mismatch");
    CHECK(state_fields_equal(&invalid, &before),
          "underlying step failure changed state");
    CHECK(memcmp(invalid_bytes, before_bytes, sizeof(invalid_bytes)) == 0,
          "underlying step failure changed word");
    CHECK(transition_equal(&receipt, &before_receipt),
          "underlying step failure changed receipt");

    qbl_retained_state_u64 null_word = {1, 1, 0, 0, 0, NULL, 8, 0};
    CHECK(qbl_step_record_u64(&null_word, &receipt) ==
              QBL_STATUS_INVALID_WORD,
          "null word pointer status mismatch");

    uint8_t overlap_bytes[2] = {0};
    qbl_retained_state_u64 overlap = {1, 1, 0, 0, 0, overlap_bytes, 8, 0};
    CHECK(qbl_step_record_u64(
              &overlap,
              (qbl_transition_u64 *)((uint8_t *)&overlap + 8)) ==
              QBL_STATUS_INVALID_STATE,
          "partial state/receipt overlap was not rejected");

    qbl_retained_state_u64 word_alias = {1, 1, 0, 0, 0, NULL, 8, 0};
    word_alias.word_bytes = (uint8_t *)&word_alias;
    CHECK(qbl_step_record_u64(&word_alias, &receipt) ==
              QBL_STATUS_INVALID_WORD,
          "word target aliasing retained state was not rejected");
    return 0;
}

static uint64_t rng_state = UINT64_C(0xd1b54a32d192ed03);

static uint64_t next_random(void) {
    uint64_t x = rng_state;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    rng_state = x;
    return x;
}

static void fill_valid_prefix(uint8_t *bytes, uint64_t capacity,
                              uint64_t length) {
    const uint64_t byte_count = (capacity + UINT64_C(3)) >> 2;
    memset(bytes, 0, (size_t)byte_count);
    for (uint64_t i = 0; i < length; ++i) {
        const uint32_t code = (uint32_t)(1 + (next_random() % 3));
        const uint32_t shift = (uint32_t)((i & UINT64_C(3)) << 1);
        bytes[i >> 2] |= (uint8_t)(code << shift);
    }
}

static int compare_one(qbl_retained_state_u64 input) {
    enum { CAPACITY = 256, BYTE_COUNT = 64 };
    uint8_t assembly_bytes[BYTE_COUNT];
    uint8_t reference_bytes[BYTE_COUNT];
    fill_valid_prefix(assembly_bytes, CAPACITY, input.word_length);
    memcpy(reference_bytes, assembly_bytes, sizeof(assembly_bytes));

    qbl_retained_state_u64 assembly_state = input;
    qbl_retained_state_u64 reference_state = input;
    assembly_state.word_bytes = assembly_bytes;
    reference_state.word_bytes = reference_bytes;
    assembly_state.word_capacity = CAPACITY;
    reference_state.word_capacity = CAPACITY;

    qbl_transition_u64 assembly_receipt;
    qbl_transition_u64 reference_receipt;
    memset(&assembly_receipt, 0xa5, sizeof(assembly_receipt));
    memset(&reference_receipt, 0xa5, sizeof(reference_receipt));

    const uint32_t assembly_status =
        qbl_step_record_u64(&assembly_state, &assembly_receipt);
    const uint32_t reference_status =
        qbl_reference_step_record_u64(&reference_state, &reference_receipt);
    CHECK(assembly_status == reference_status,
          "record status mismatch A=%" PRIu64 " k=%" PRIu64
          " q=(%" PRIu64 ",%" PRIu64 ") len=%" PRIu64,
          input.domain, input.local_position, input.u, input.v,
          input.word_length);
    CHECK(state_fields_equal(&assembly_state, &reference_state),
          "record state mismatch");
    CHECK(memcmp(assembly_bytes, reference_bytes, sizeof(assembly_bytes)) == 0,
          "record bytes mismatch");
    CHECK(transition_equal(&assembly_receipt, &reference_receipt),
          "record receipt mismatch");
    return 0;
}

static int test_generated_differential(void) {
    const uint64_t cases = 300000;
    for (uint64_t i = 0; i < cases; ++i) {
        const uint64_t domain = next_random() % 9;
        const uint64_t phase_positions = UINT64_C(6) << domain;
        const uint64_t k = next_random() % phase_positions;
        uint64_t u = next_random();
        uint64_t v = next_random();
        if (u == 0) {
            u = 1;
        }
        if (v == 0) {
            v = 1;
        }
        if (u > v) {
            const uint64_t t = u;
            u = v;
            v = t;
        }
        qbl_retained_state_u64 state = {
            u, v, domain, k, next_random(), NULL, 256, next_random() % 255};
        CHECK(compare_one(state) == 0,
              "generated differential failure at case %" PRIu64, i);
    }
    printf("CP4 generated differential states: %" PRIu64 "\n", cases);
    return 0;
}

static int replay_matches(const uint8_t *bytes, uint64_t length,
                          const qbl_retained_state_u64 *expected) {
    qbl_custody_state_u64 replay = {1, 1, 0, 0, 0};
    for (uint64_t i = 0; i < length; ++i) {
        uint32_t recorded = 0;
        qbl_transition_u64 receipt;
        if (qbl_word_get_u2(bytes, length, i, &recorded) != QBL_STATUS_OK) {
            return 0;
        }
        if (qbl_step_u64(&replay, &receipt) != QBL_STATUS_OK) {
            return 0;
        }
        if (receipt.primitive != recorded) {
            return 0;
        }
    }
    return replay.u == expected->u && replay.v == expected->v &&
           replay.domain == expected->domain &&
           replay.local_position == expected->local_position &&
           replay.quarter_turns == expected->quarter_turns;
}

static int test_64_prefix_replay_and_no_cadence(void) {
    static const char expected_word[] =
        "BQQBBBQBQBBQBBLBQBQBBQBQBBQBQBQBBQBQBBQBQBBBLQBQBBQBQBBQBQBBQBQB";
    static const uint8_t expected_bytes[16] = {
        0x69, 0x65, 0x96, 0x75, 0x66, 0x99, 0x65, 0x66,
        0x99, 0x65, 0x56, 0x9b, 0x65, 0x96, 0x59, 0x66};
    uint8_t bytes[16] = {0};
    qbl_retained_state_u64 state = {1, 1, 0, 0, 0, bytes, 64, 0};
    qbl_transition_u64 receipt;
    char word[65];

    for (uint64_t i = 0; i < 64; ++i) {
        CHECK(qbl_step_record_u64(&state, &receipt) == QBL_STATUS_OK,
              "64-prefix record failed at %" PRIu64, i + 1);
    }
    CHECK(decode_word(bytes, 64, word), "64-prefix decode failed");
    CHECK(strcmp(word, expected_word) == 0, "64-prefix word mismatch");
    CHECK(memcmp(bytes, expected_bytes, sizeof(expected_bytes)) == 0,
          "64-prefix packed bytes mismatch");
    CHECK(word[63] == 'B', "transition 64 was not B");
    CHECK(state.domain == 2 && state.local_position == 8 &&
              state.u == UINT64_C(63245986) &&
              state.v == UINT64_C(102334155) &&
              state.quarter_turns == 24,
          "64-prefix final state mismatch");
    CHECK(replay_matches(bytes, 64, &state), "exact replay failed");

    uint8_t tampered[16];
    memcpy(tampered, bytes, sizeof(tampered));
    const uint64_t index = 20;
    const uint32_t shift = (uint32_t)((index & UINT64_C(3)) << 1);
    tampered[index >> 2] ^= (uint8_t)(UINT8_C(1) << shift);
    CHECK(!replay_matches(tampered, 64, &state),
          "tampered history was not detected");
    puts("CP4 64-prefix replay: PASS; transition 64 remains B");
    return 0;
}

static int test_decoder_rejects_unused_slot(void) {
    const uint8_t bytes[1] = {0};
    uint32_t primitive = 0xa5a5a5a5u;
    CHECK(qbl_word_get_u2(bytes, 1, 0, &primitive) ==
              QBL_STATUS_INVALID_WORD,
          "decoder accepted 00 as a primitive");
    return 0;
}

int main(void) {
    CHECK(test_abi() == 0, "ABI test failed");
    CHECK(test_first_domain_word() == 0, "first-domain word test failed");
    CHECK(test_four_slot_boundaries() == 0, "slot boundary test failed");
    CHECK(test_failure_atomicity() == 0, "failure atomicity test failed");
    CHECK(test_generated_differential() == 0,
          "generated differential test failed");
    CHECK(test_64_prefix_replay_and_no_cadence() == 0,
          "64-prefix replay test failed");
    CHECK(test_decoder_rejects_unused_slot() == 0,
          "decoder negative control failed");
    puts("PASS: CP4 exact packed primitive-word custody");
    return 0;
}
