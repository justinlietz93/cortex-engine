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

static double run_kernel(uint64_t iterations, uint64_t *checksum) {
    struct timespec start;
    struct timespec end;
    qbl_pair_u64 pair = {55, 89};
    uint64_t sum = 0;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (uint64_t i = 0; i < iterations; ++i) {
        pair.u = 55 + (i & 1);
        pair.v = 89 + (i & 1);
        const uint32_t status = qbl_b_u64(&pair);
        sum = sum * UINT64_C(1315423911) + pair.u + pair.v + status;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    *checksum = sum;
    return seconds_between(start, end);
}

static double run_reference(uint64_t iterations, uint64_t *checksum) {
    struct timespec start;
    struct timespec end;
    qbl_pair_u64 pair = {55, 89};
    uint64_t sum = 0;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (uint64_t i = 0; i < iterations; ++i) {
        pair.u = 55 + (i & 1);
        pair.v = 89 + (i & 1);
        const uint32_t status = qbl_reference_b_u64(&pair);
        sum = sum * UINT64_C(1315423911) + pair.u + pair.v + status;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    *checksum = sum;
    return seconds_between(start, end);
}

int main(void) {
    const uint64_t iterations = UINT64_C(20000000);
    uint64_t kernel_checksum = 0;
    uint64_t reference_checksum = 0;
    const double kernel_seconds = run_kernel(iterations, &kernel_checksum);
    const double reference_seconds =
        run_reference(iterations, &reference_checksum);

    printf("{\n");
    printf("  \"iterations\": %" PRIu64 ",\n", iterations);
    printf("  \"assembly_seconds\": %.9f,\n", kernel_seconds);
    printf("  \"assembly_ns_per_call\": %.6f,\n",
           kernel_seconds * 1e9 / (double)iterations);
    printf("  \"assembly_calls_per_second\": %.3f,\n",
           (double)iterations / kernel_seconds);
    printf("  \"reference_seconds\": %.9f,\n", reference_seconds);
    printf("  \"reference_ns_per_call\": %.6f,\n",
           reference_seconds * 1e9 / (double)iterations);
    printf("  \"kernel_checksum\": %" PRIu64 ",\n", kernel_checksum);
    printf("  \"reference_checksum\": %" PRIu64 "\n", reference_checksum);
    printf("}\n");
    return kernel_checksum == reference_checksum ? 0 : 1;
}
