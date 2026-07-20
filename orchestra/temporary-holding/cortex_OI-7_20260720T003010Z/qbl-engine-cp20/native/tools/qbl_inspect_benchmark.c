#define _POSIX_C_SOURCE 200809L
#include "qbl_abi.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>

static double seconds_between(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) / 1000000000.0;
}

typedef uint32_t (*inspect_fn)(const qbl_inspect_state_u64 *,
                              qbl_inspection_u64 *);

static double run(inspect_fn function, uint64_t iterations, uint64_t *checksum) {
    struct timespec start;
    struct timespec end;
    qbl_inspect_state_u64 state = {55, 89, 1, 0, 5};
    qbl_inspection_u64 inspection;
    uint64_t sum = 0;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (uint64_t i = 0; i < iterations; ++i) {
        state.u = 55 + (i & 1);
        state.v = 89 + (i & 1);
        state.local_position = i % 12;
        const uint32_t status = function(&state, &inspection);
        sum = sum * UINT64_C(1315423911) + inspection.primitive +
              inspection.global_position + inspection.capacity_exponent +
              status;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    *checksum = sum;
    return seconds_between(start, end);
}

int main(void) {
    const uint64_t iterations = UINT64_C(20000000);
    uint64_t assembly_checksum = 0;
    uint64_t reference_checksum = 0;
    const double assembly_seconds =
        run(qbl_inspect_u64, iterations, &assembly_checksum);
    const double reference_seconds =
        run(qbl_reference_inspect_u64, iterations, &reference_checksum);

    printf("{\n");
    printf("  \"iterations\": %" PRIu64 ",\n", iterations);
    printf("  \"assembly_seconds\": %.9f,\n", assembly_seconds);
    printf("  \"assembly_ns_per_inspection\": %.6f,\n",
           assembly_seconds * 1e9 / (double)iterations);
    printf("  \"assembly_inspections_per_second\": %.3f,\n",
           (double)iterations / assembly_seconds);
    printf("  \"reference_seconds\": %.9f,\n", reference_seconds);
    printf("  \"reference_ns_per_inspection\": %.6f,\n",
           reference_seconds * 1e9 / (double)iterations);
    printf("  \"assembly_checksum\": %" PRIu64 ",\n",
           assembly_checksum);
    printf("  \"reference_checksum\": %" PRIu64 "\n",
           reference_checksum);
    printf("}\n");
    return assembly_checksum == reference_checksum ? 0 : 1;
}
