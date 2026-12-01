#include "allocation.h"

static bf_status check(const bf_geometry *g, const uint8_t *fat, size_t n) {
    if (!g || !fat || (g->entry_bytes != 2 && g->entry_bytes != 4) ||
        !g->cluster_bytes || !g->cluster_count ||
        g->cluster_count > UINT32_C(0x10000000)) return BF_INVALID;
    if (g->cluster_count + 1 > g->fat_bytes / g->entry_bytes ||
        g->cluster_count + 1 > n / g->entry_bytes) return BF_RANGE;
    return BF_OK;
}
static uint32_t decode(const uint8_t *p, uint32_t width) {
    uint32_t v = 0, i;
    for (i = 0; i < width; ++i) v = (v << 8) | p[i];
    return v;
}
bf_status bf_fat_entry(const bf_geometry *g, const uint8_t *fat, size_t n, uint32_t cluster, uint32_t *value) {
    bf_status s = check(g, fat, n);
    if (s != BF_OK) return s;
    if (!value) return BF_INVALID;
    if (!cluster || cluster > g->cluster_count) return BF_RANGE;
    *value = decode(fat + (size_t)cluster * g->entry_bytes, g->entry_bytes);
    return BF_OK;
}
bf_status bf_count_space(const bf_geometry *g, const uint8_t *fat, size_t n, bf_space *out) {
    bf_space r = {0};
    uint64_t i;
    bf_status s = check(g, fat, n);
    if (s != BF_OK) return s;
    if (!out) return BF_INVALID;
    if (g->cluster_count > UINT64_MAX / g->cluster_bytes) return BF_RANGE;
    for (i = 1; i <= g->cluster_count; ++i) {
        if (decode(fat + (size_t)i * g->entry_bytes, g->entry_bytes) == 0) ++r.free_clusters;
        else ++r.used_clusters;
    }
    r.free_bytes = r.free_clusters * g->cluster_bytes;
    *out = r;
    return BF_OK;
}
