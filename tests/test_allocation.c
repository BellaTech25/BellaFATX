#include "../core/allocation.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    bf_geometry g = {0};
    bf_space s;
    uint32_t v;
    const uint8_t fat16[] = {255,255,255,255,0,0,0,4,0,0};
    const uint8_t fat32[] = {255,255,255,255,255,255,255,255,0,0,0,0,0,0,0,4,0,0,0,0};
    g.cluster_count=4; g.cluster_bytes=4096; g.entry_bytes=2; g.fat_bytes=4096;
    assert(bf_count_space(&g,fat16,sizeof fat16,&s)==BF_OK);
    assert(s.free_clusters==2 && s.used_clusters==2 && s.free_bytes==8192);
    assert(bf_fat_entry(&g,fat16,sizeof fat16,3,&v)==BF_OK && v==4);
    assert(bf_fat_entry(&g,fat16,sizeof fat16,0,&v)==BF_RANGE);
    assert(bf_count_space(&g,fat16,sizeof fat16-1,&s)==BF_RANGE);
    g.entry_bytes=4;
    assert(bf_count_space(&g,fat32,sizeof fat32,&s)==BF_OK && s.free_bytes==8192);
    assert(bf_fat_entry(&g,fat32,sizeof fat32,1,&v)==BF_OK && v==UINT32_MAX);
    assert(bf_fat_entry(&g,fat32,sizeof fat32,5,&v)==BF_RANGE);
    g.entry_bytes=3;
    assert(bf_count_space(&g,fat32,sizeof fat32,&s)==BF_INVALID);
    puts("allocation tests passed");
    return 0;
}
