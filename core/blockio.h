#ifndef BF_BLOCKIO_H
#define BF_BLOCKIO_H
#include "partition.h"
/* Exact aligned backend reads. Scratch must be one sector, correctly aligned
   for the backend, and must not overlap destination or context metadata.
   Caller serializes access to scratch. No write operation is provided. */
typedef struct {
    bf_read_at read_aligned;
    void *context;
    uint64_t device_bytes;
    size_t sector_bytes;
    uint8_t *scratch;
    size_t scratch_bytes;
} bf_block_reader;
bf_status bf_block_read(const bf_block_reader *b, uint64_t offset, uint8_t *dst, size_t length);
typedef struct {
    const bf_block_reader *device;
    const bf_partition *partition;
} bf_partition_reader;
bf_status bf_partition_read(void *context, uint64_t offset, uint8_t *dst, size_t length);
#endif
