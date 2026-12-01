#include "chain.h"

/* Conservative end-marker handling: only canonical all-ones EOC accepted
   until additional on-disk marker variants are independently verified. */
static bf_status next(const bf_geometry *g, const uint8_t *fat, size_t n, uint32_t c, uint32_t *v) {
    bf_status s = bf_fat_entry(g,fat,n,c,v);
    if (s != BF_OK) return s;
    if (*v == (g->entry_bytes == 2 ? UINT32_C(0xffff) : UINT32_MAX)) {
        *v=0; return BF_OK;
    }
    if (!*v || *v > g->cluster_count ||
        *v >= (g->entry_bytes == 2 ? UINT32_C(0xfff0) : UINT32_C(0xfffffff0))) return BF_INVALID;
    return BF_OK;
}
bf_status bf_chain_length(const bf_geometry *g, const uint8_t *fat, size_t n, uint32_t first, uint64_t *count) {
    uint32_t slow=first, fast=first, v;
    uint64_t len=0;
    bf_status s;
    if (!g || !fat || !count || !first) return BF_INVALID;
    while (slow) {
        if (len >= g->cluster_count) return BF_INVALID;
        s=next(g,fat,n,slow,&slow);
        if (s != BF_OK) return s;
        ++len;
        if (fast) {
            s=next(g,fat,n,fast,&v);
            if (s != BF_OK) return s;
            fast=v;
            if (fast) {
                s=next(g,fat,n,fast,&v);
                if (s != BF_OK) return s;
                fast=v;
            }
        }
        if (slow && slow==fast) return BF_INVALID;
    }
    *count=len;
    return BF_OK;
}
