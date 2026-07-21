#ifndef PHASE_CELL_SNAPSHOT_V1_H
#define PHASE_CELL_SNAPSHOT_V1_H

#include "phase_wide_v0.h"

#include <stddef.h>
#include <stdint.h>

#define PCS_V1_VERSION 1u
#define PCS_V1_HEADER_SIZE 160u
#define PCS_V1_AXIS_RECORD_SIZE 136u
#define PCS_V1_WORLD_HEADER_SIZE 64u
#define PCS_V1_OBJECT_RECORD_SIZE 64u
#define PCS_V1_FLAG_WORDLESS 1u
#define PCS_V1_MAX_SIZE (PCS_V1_HEADER_SIZE + PWW_AXIS_STORAGE * PCS_V1_AXIS_RECORD_SIZE + PCS_V1_WORLD_HEADER_SIZE + WC_CP7_OBJECT_CAPACITY * PCS_V1_OBJECT_RECORD_SIZE)

#define PCS_STATUS_OK 0u
#define PCS_STATUS_NULL 1u
#define PCS_STATUS_BUFFER_SMALL 2u
#define PCS_STATUS_INVALID_CELL 3u
#define PCS_STATUS_INVALID_SNAPSHOT 4u
#define PCS_STATUS_UNSUPPORTED_VERSION 5u
#define PCS_STATUS_CHECKSUM 6u

#define PCS_CHECKSUM_OFFSET 40u

typedef struct pcs_receipt_v1 {
    uint32_t status;
    uint32_t snapshot_version;
    uint64_t snapshot_bytes;
    uint64_t source_zone_key;
    uint64_t source_local_commit_id;
    uint64_t phase_fingerprint;
    uint64_t world_fingerprint;
} pcs_receipt_v1;

size_t pcs_snapshot_size_v1(const pww_cell_v0 *cell);
uint64_t pcs_crc64_ecma(const uint8_t *bytes, size_t length);
uint32_t pcs_snapshot_encode_v1(const pww_cell_v0 *cell,
                                uint8_t *output,
                                size_t output_capacity,
                                pcs_receipt_v1 *receipt);
uint32_t pcs_snapshot_decode_v1(const uint8_t *bytes,
                                size_t length,
                                pww_cell_v0 *destination,
                                pcs_receipt_v1 *receipt);

#endif
