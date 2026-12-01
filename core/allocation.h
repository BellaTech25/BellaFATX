#ifndef BF_ALLOCATION_H
#define BF_ALLOCATION_H
#include "fatx.h"
typedef struct { uint64_t free_clusters, used_clusters, free_bytes; } bf_space;
/* FAT buffer starts at geometry.fat_offset, including reserved entry zero. */
bf_status bf_fat_entry(const bf_geometry *g, const uint8_t *fat, size_t n, uint32_t cluster, uint32_t *value);
bf_status bf_count_space(const bf_geometry *g, const uint8_t *fat, size_t n, bf_space *out);
#endif
