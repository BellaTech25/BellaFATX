#ifndef BF_PARTITION_H
#define BF_PARTITION_H
#include "read.h"
typedef struct { uint64_t offset, length; bf_geometry geometry; } bf_partition;
#define BF_RETAIL_CONTENT_OFFSET UINT64_C(0x130eb0000)
#define BF_RETAIL_COMPAT_OFFSET UINT64_C(0x120eb0000)
#define BF_RETAIL_COMPAT_LENGTH UINT64_C(0x10000000)
/* Explicit retail layout only. Reader uses whole-image offsets here.
   Successful probing is not proof of disk identity or filesystem integrity. */
bf_status bf_probe_retail_content(uint64_t image_bytes, bf_read_at reader, void *ctx, bf_partition *out);
bf_status bf_probe_retail_compat(uint64_t image_bytes, bf_read_at reader, void *ctx, bf_partition *out);
/* Bounds-checked translation of a partition-relative request. */
bf_status bf_partition_translate(const bf_partition *p, uint64_t relative, size_t length, uint64_t *absolute);
#endif
