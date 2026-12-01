#ifndef BF_READ_H
#define BF_READ_H
#include "chain.h"
/* Reader must return BF_OK only after filling the entire requested buffer.
   Offsets are partition-relative. Caller keeps geometry and FAT stable.
   This portable interface performs no physical I/O itself. */
typedef bf_status (*bf_read_at)(void *context, uint64_t offset, uint8_t *buffer, size_t length);
bf_status bf_read_file(const bf_geometry *g, const uint8_t *fat, size_t fat_size,
    uint32_t first_cluster, uint32_t file_size, uint64_t offset,
    uint8_t *buffer, size_t requested, bf_read_at reader, void *context, size_t *completed);
#endif
