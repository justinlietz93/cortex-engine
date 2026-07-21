#include "qbl_abi.h"

#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AXIS_CAPACITY 64

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "usage: %s <transitions> <output>\n", argv[0]);
        return 2;
    }
    char *end = NULL;
    errno = 0;
    const uint64_t transitions = strtoull(argv[1], &end, 10);
    if (errno != 0 || end == argv[1] || *end != '\0') {
        fputs("invalid transition count\n", stderr);
        return 2;
    }

    qbl_orthad_axis_u128 axes[AXIS_CAPACITY];
    memset(axes, 0, sizeof(axes));
    axes[0].origin_product_lo = 1;
    axes[0].current_product_lo = 1;
    axes[0].flags = QBL_ORTHAD_AXIS_ACTIVE;
    qbl_orthad_local_state_u64 state = {
        1, 1, 0, 0, 0, axes, AXIS_CAPACITY, 1,
    };

    for (uint64_t i = 0; i < transitions; ++i) {
        qbl_transition_u64 receipt;
        memset(&receipt, 0, sizeof(receipt));
        const uint32_t status = qbl_step_orthad_local_u64(&state, &receipt);
        if (status != QBL_STATUS_OK) {
            fprintf(stderr, "transition %" PRIu64 " failed: %u\n", i + 1, status);
            return 1;
        }
    }

    uint8_t bytes[4096];
    uint64_t written = 0;
    const uint32_t status =
        qbl_snapshot_write_u64(&state, bytes, sizeof(bytes), &written);
    if (status != QBL_STATUS_OK) {
        fprintf(stderr, "snapshot failed: %u\n", status);
        return 1;
    }

    FILE *output = fopen(argv[2], "wb");
    if (output == NULL) {
        perror("fopen");
        return 1;
    }
    if (fwrite(bytes, 1, (size_t)written, output) != written) {
        perror("fwrite");
        fclose(output);
        return 1;
    }
    if (fclose(output) != 0) {
        perror("fclose");
        return 1;
    }

    printf("snapshot_bytes=%" PRIu64 "\n", written);
    printf("stored_word_bytes=0\n");
    printf("A=%" PRIu64 " k=%" PRIu64 " quarter_turns=%" PRIu64
           " q=(%" PRIu64 ",%" PRIu64 ") axis_count=%" PRIu64 "\n",
           state.domain, state.local_position, state.quarter_turns,
           state.u, state.v, state.axis_count);
    return 0;
}
