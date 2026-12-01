#include "read.h"

bf_status bf_read_file(const bf_geometry *g, const uint8_t *fat, size_t fat_size,
    uint32_t first_cluster, uint32_t file_size, uint64_t offset,
    uint8_t *buffer, size_t requested, bf_read_at reader, void *context, size_t *completed) {
    uint64_t chain_count, required, skip, within, base, remaining;
    uint32_t cluster, next;
    size_t take;
    bf_status s;
    if (!completed) return BF_INVALID;
    *completed=0;
    if (!g || !g->cluster_bytes || !reader || (!buffer && requested)) return BF_INVALID;
    if (offset >= file_size || !requested) return BF_OK;
    if (!fat || !first_cluster) return BF_INVALID;
    required=((uint64_t)file_size-1)/g->cluster_bytes+1;
    s=bf_chain_length(g,fat,fat_size,first_cluster,&chain_count);
    if (s!=BF_OK) return s;
    if (chain_count<required) return BF_INVALID;
    remaining=(uint64_t)file_size-offset;
    if (remaining>requested) remaining=requested;
    skip=offset/g->cluster_bytes;
    within=offset%g->cluster_bytes;
    cluster=first_cluster;
    while (skip--) {
        s=bf_fat_entry(g,fat,fat_size,cluster,&next);
        if (s!=BF_OK) return s;
        cluster=next;
    }
    while (remaining) {
        s=bf_cluster_offset(g,cluster,&base);
        if (s!=BF_OK) return s;
        take=(size_t)((g->cluster_bytes-within<remaining)?g->cluster_bytes-within:remaining);
        if (base>UINT64_MAX-within || base+within>UINT64_MAX-take) return BF_RANGE;
        s=reader(context,base+within,buffer+*completed,take);
        if (s!=BF_OK) return s;
        *completed+=take;
        remaining-=take;
        within=0;
        if (remaining) {
            s=bf_fat_entry(g,fat,fat_size,cluster,&next);
            if (s!=BF_OK) return s;
            cluster=next;
        }
    }
    return BF_OK;
}
