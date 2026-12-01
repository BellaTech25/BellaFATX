#include "enumerate.h"

bf_status bf_dir_enumerate(const bf_geometry *g, const uint8_t *fat, size_t fat_size,
    uint32_t first, uint8_t *scratch, size_t scratch_size,
    bf_read_at reader, void *read_context, bf_dir_visit visit, void *visit_context,
    uint64_t *visited) {
    uint64_t count, i, base;
    size_t off, bytes;
    uint32_t cluster=first, next;
    bf_dirent entry;
    bf_status s;
    if (!visited) return BF_INVALID;
    *visited=0;
    if (!g || !fat || !scratch || !reader || !visit || !first ||
        !g->cluster_bytes || g->cluster_bytes % BF_DIRENT_BYTES ||
        g->cluster_bytes > scratch_size) return BF_INVALID;
    bytes=(size_t)g->cluster_bytes;
    s=bf_chain_length(g,fat,fat_size,first,&count);
    if (s!=BF_OK) return s;
    for (i=0;i<count;++i) {
        s=bf_cluster_offset(g,cluster,&base);
        if (s!=BF_OK) return s;
        if (base>UINT64_MAX-bytes) return BF_RANGE;
        s=reader(read_context,base,scratch,bytes);
        if (s!=BF_OK) return s;
        for (off=0;off<bytes;off+=BF_DIRENT_BYTES) {
            s=bf_dir_parse(g,scratch+off,BF_DIRENT_BYTES,&entry);
            if (s!=BF_OK) return s;
            if (entry.kind==BF_DIR_END) return BF_OK;
            if (entry.kind==BF_DIR_DELETED) continue;
            if (*visited==UINT64_MAX) return BF_RANGE;
            s=visit(visit_context,&entry);
            if (s!=BF_OK) return s;
            ++*visited;
        }
        if (i+1<count) {
            s=bf_fat_entry(g,fat,fat_size,cluster,&next);
            if (s!=BF_OK) return s;
            cluster=next;
        }
    }
    return BF_OK;
}
