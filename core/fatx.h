#ifndef BELLA_FATX_H
#define BELLA_FATX_H
#include <stdint.h>
#include <stddef.h>
typedef struct {
    uint32_t volume_id, sectors_per_cluster, root_cluster, entry_bytes;
    uint64_t cluster_bytes, fat_offset, fat_bytes, data_offset, cluster_count;
} bf_geometry;
typedef enum { BF_OK=0, BF_INVALID, BF_UNSUPPORTED, BF_RANGE } bf_status;
/* Xbox 360 big-endian XTAF, 512-byte logical sectors only. Offsets relative to partition. */
bf_status bf_parse(const uint8_t *header, size_t header_size, uint64_t partition_bytes, bf_geometry *out);
bf_status bf_cluster_offset(const bf_geometry *g, uint32_t cluster, uint64_t *offset);
#endif
