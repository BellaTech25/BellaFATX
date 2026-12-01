#ifndef BF_DIRECTORY_H
#define BF_DIRECTORY_H
#include "fatx.h"
#define BF_DIRENT_BYTES 64u
#define BF_NAME_MAX 42u
typedef enum { BF_DIR_LIVE, BF_DIR_DELETED, BF_DIR_END } bf_dir_kind;
typedef struct {
    bf_dir_kind kind;
    uint8_t attributes, name_length;
    char name[BF_NAME_MAX+1];
    uint32_t first_cluster, file_size;
} bf_dirent;
/* Parse a single on-disk entry; output unchanged on error. */
bf_status bf_dir_parse(const bf_geometry *g, const uint8_t *entry, size_t n, bf_dirent *out);
#endif
