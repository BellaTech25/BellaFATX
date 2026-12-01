#include "fatx.h"
static uint32_t be32(const uint8_t *p) {
    return ((uint32_t)p[0]<<24)|((uint32_t)p[1]<<16)|((uint32_t)p[2]<<8)|p[3];
}
bf_status bf_parse(const uint8_t *h, size_t n, uint64_t bytes, bf_geometry *out) {
    bf_geometry g = {0};
    uint64_t max_clusters, raw_fat;
    if (!h || !out || n < 16 || bytes % 512 || bytes < 12288) return BF_INVALID;
    if (h[0]!='X'||h[1]!='T'||h[2]!='A'||h[3]!='F') return BF_UNSUPPORTED;
    g.volume_id=be32(h+4); g.sectors_per_cluster=be32(h+8); g.root_cluster=be32(h+12);
    if (g.sectors_per_cluster<8 || g.sectors_per_cluster>128 ||
        (g.sectors_per_cluster & (g.sectors_per_cluster-1))) return BF_UNSUPPORTED;
    g.cluster_bytes=(uint64_t)g.sectors_per_cluster*512;
    max_clusters=bytes/g.cluster_bytes+1;
    if (max_clusters>UINT64_C(0x10000001)) return BF_RANGE;
    g.entry_bytes=max_clusters<0xfff0 ? 2 : 4;
    raw_fat=max_clusters*g.entry_bytes;
    g.fat_offset=4096;
    g.fat_bytes=(raw_fat+4095)&~UINT64_C(4095);
    g.data_offset=g.fat_offset+g.fat_bytes;
    if (g.data_offset>=bytes) return BF_RANGE;
    g.cluster_count=(bytes-g.data_offset)/g.cluster_bytes;
    if (!g.root_cluster || g.root_cluster>g.cluster_count) return BF_RANGE;
    *out=g;
    return BF_OK;
}
bf_status bf_cluster_offset(const bf_geometry *g, uint32_t cluster, uint64_t *offset) {
    uint64_t i;
    if (!g || !offset || !cluster || cluster>g->cluster_count || !g->cluster_bytes) return BF_RANGE;
    i=(uint64_t)cluster-1;
    if (i>(UINT64_MAX-g->data_offset)/g->cluster_bytes) return BF_RANGE;
    *offset=g->data_offset+i*g->cluster_bytes;
    return BF_OK;
}
