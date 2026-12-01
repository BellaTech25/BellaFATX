#ifndef BF_ENUMERATE_H
#define BF_ENUMERATE_H
#include "directory.h"
#include "read.h"
/* Visit live entries in disk order. Callback errors stop enumeration.
   Scratch is caller-owned, at least cluster_bytes bytes, and must not alias FAT.
   FAT, geometry and directory data must remain stable throughout the call.
   visited reports successful callbacks even on subsequent error. */
typedef bf_status (*bf_dir_visit)(void *context, const bf_dirent *entry);
bf_status bf_dir_enumerate(const bf_geometry *g, const uint8_t *fat, size_t fat_size,
    uint32_t first, uint8_t *scratch, size_t scratch_size,
    bf_read_at reader, void *read_context, bf_dir_visit visit, void *visit_context,
    uint64_t *visited);
#endif
