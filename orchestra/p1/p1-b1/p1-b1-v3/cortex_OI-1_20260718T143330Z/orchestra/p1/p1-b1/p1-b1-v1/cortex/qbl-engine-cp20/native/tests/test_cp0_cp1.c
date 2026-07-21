#include "qbl_abi.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define CHECK(condition, ...)                                                   \
    do {                                                                        \
        if (!(condition)) {                                                     \
            fprintf(stderr, "FAIL %s:%d: ", __FILE__, __LINE__);              \
            fprintf(stderr, __VA_ARGS__);                                       \
            fputc('\n', stderr);                                                \
            return 1;                                                           \
        }                                                                       \
    } while (0)

static int pair_equal(qbl_pair_u64 lhs, qbl_pair_u64 rhs) {
    return lhs.u == rhs.u && lhs.v == rhs.v;
}

static int test_abi_probe(void) {
    CHECK(qbl_kernel_abi_version() == QBL_ABI_VERSION_V0,
          "ABI version mismatch: got 0x%08" PRIx32,
          qbl_kernel_abi_version());
    CHECK(qbl_kernel_pair_size() == sizeof(qbl_pair_u64),
          "pair size mismatch");
    CHECK(qbl_kernel_pair_align() == _Alignof(qbl_pair_u64),
          "pair alignment mismatch");
    CHECK(qbl_kernel_pair_u_offset() == offsetof(qbl_pair_u64, u),
          "u offset mismatch");
    CHECK(qbl_kernel_pair_v_offset() == offsetof(qbl_pair_u64, v),
          "v offset mismatch");
    return 0;
}

static int test_failure_atomicity(void) {
    CHECK(qbl_b_u64(NULL) == QBL_STATUS_NULL,
          "NULL input did not return QBL_STATUS_NULL");

    qbl_pair_u64 zero = {0, 1};
    const qbl_pair_u64 zero_before = zero;
    CHECK(qbl_b_u64(&zero) == QBL_STATUS_INVALID_PAIR,
          "zero pair did not fail as invalid");
    CHECK(pair_equal(zero, zero_before), "zero pair mutated on failure");

    qbl_pair_u64 reversed = {8, 5};
    const qbl_pair_u64 reversed_before = reversed;
    CHECK(qbl_b_u64(&reversed) == QBL_STATUS_INVALID_PAIR,
          "reversed pair did not fail as invalid");
    CHECK(pair_equal(reversed, reversed_before),
          "reversed pair mutated on failure");

    qbl_pair_u64 overflow = {UINT64_MAX - 1, UINT64_MAX};
    const qbl_pair_u64 overflow_before = overflow;
    CHECK(qbl_b_u64(&overflow) == QBL_STATUS_OVERFLOW,
          "overflow pair did not report overflow");
    CHECK(pair_equal(overflow, overflow_before),
          "overflow pair mutated on failure");
    return 0;
}

static int test_known_corridor(void) {
    static const qbl_pair_u64 expected[] = {
        {1, 1},
        {1, 2},
        {2, 3},
        {3, 5},
        {5, 8},
        {8, 13},
        {13, 21},
        {21, 34},
        {34, 55},
        {55, 89},
        {89, 144},
    };

    qbl_pair_u64 pair = expected[0];
    for (size_t i = 1; i < sizeof(expected) / sizeof(expected[0]); ++i) {
        CHECK(qbl_b_u64(&pair) == QBL_STATUS_OK,
              "corridor step %zu failed", i);
        CHECK(pair_equal(pair, expected[i]),
              "corridor step %zu got (%" PRIu64 ",%" PRIu64
              ") expected (%" PRIu64 ",%" PRIu64 ")",
              i, pair.u, pair.v, expected[i].u, expected[i].v);
    }

    CHECK(pair.u == 89 && pair.v == 144,
          "next-domain witness does not end at (89,144)");
    return 0;
}

static int test_exhaustive_reference_equivalence(void) {
    uint64_t checked = 0;
    for (uint64_t u = 1; u <= 1024; ++u) {
        for (uint64_t v = u; v <= 1024; ++v) {
            qbl_pair_u64 assembly_pair = {u, v};
            qbl_pair_u64 reference_pair = {u, v};
            const uint32_t assembly_status = qbl_b_u64(&assembly_pair);
            const uint32_t reference_status =
                qbl_reference_b_u64(&reference_pair);

            CHECK(assembly_status == reference_status,
                  "status mismatch for (%" PRIu64 ",%" PRIu64 ")",
                  u, v);
            CHECK(pair_equal(assembly_pair, reference_pair),
                  "state mismatch for (%" PRIu64 ",%" PRIu64 ")",
                  u, v);
            ++checked;
        }
    }

    printf("exhaustive ordered-pair cases: %" PRIu64 "\n", checked);
    return 0;
}

static int test_u64_corridor_boundary(void) {
    qbl_pair_u64 assembly_pair = {1, 1};
    qbl_pair_u64 reference_pair = {1, 1};
    uint64_t successful_steps = 0;

    for (;;) {
        const qbl_pair_u64 assembly_before = assembly_pair;
        const qbl_pair_u64 reference_before = reference_pair;
        const uint32_t assembly_status = qbl_b_u64(&assembly_pair);
        const uint32_t reference_status =
            qbl_reference_b_u64(&reference_pair);

        CHECK(assembly_status == reference_status,
              "boundary status mismatch at step %" PRIu64,
              successful_steps);
        CHECK(pair_equal(assembly_pair, reference_pair),
              "boundary state mismatch at step %" PRIu64,
              successful_steps);

        if (assembly_status == QBL_STATUS_OVERFLOW) {
            CHECK(pair_equal(assembly_pair, assembly_before),
                  "assembly mutated on terminal overflow");
            CHECK(pair_equal(reference_pair, reference_before),
                  "reference mutated on terminal overflow");
            break;
        }

        CHECK(assembly_status == QBL_STATUS_OK,
              "unexpected status at corridor boundary");
        CHECK(assembly_pair.u <= assembly_pair.v,
              "ordered-pair invariant failed");
        ++successful_steps;
    }

    CHECK(successful_steps == 91,
          "expected 91 successful u64 refinements, got %" PRIu64,
          successful_steps);
    printf("u64 corridor successful steps before overflow: %" PRIu64 "\n",
           successful_steps);
    return 0;
}

int main(void) {
    CHECK(test_abi_probe() == 0, "ABI probe failed");
    CHECK(test_failure_atomicity() == 0, "failure atomicity failed");
    CHECK(test_known_corridor() == 0, "known corridor failed");
    CHECK(test_exhaustive_reference_equivalence() == 0,
          "reference equivalence failed");
    CHECK(test_u64_corridor_boundary() == 0,
          "u64 boundary test failed");

    puts("PASS CP0 ABI + CP1 balanced-refinement kernel");
    return 0;
}
