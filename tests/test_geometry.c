#include "../core/fatx.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    uint8_t h[16]={'X','T','A','F',0,0,0,1,0,0,0,32,0,0,0,1};
    bf_geometry g;
    uint64_t o;
    assert(bf_parse(h,sizeof h,64ULL*1024*1024,&g)==BF_OK);
    assert(g.cluster_bytes==16384 && g.entry_bytes==2);
    assert(g.fat_offset==4096 && g.fat_bytes==12288 && g.data_offset==16384);
    assert(bf_cluster_offset(&g,1,&o)==BF_OK && o==g.data_offset);
    assert(bf_cluster_offset(&g,0,&o)==BF_RANGE);
    assert(bf_cluster_offset(&g,(uint32_t)g.cluster_count+1,&o)==BF_RANGE);
    assert(bf_parse(h,15,64ULL*1024*1024,&g)==BF_INVALID);
    assert(bf_parse(h,sizeof h,250ULL*1000*1000*1000,&g)==BF_OK && g.entry_bytes==4);
    h[11]=3; assert(bf_parse(h,sizeof h,64ULL*1024*1024,&g)==BF_UNSUPPORTED);
    h[11]=32; h[15]=0; assert(bf_parse(h,sizeof h,64ULL*1024*1024,&g)==BF_RANGE);
    h[15]=1; h[0]='?'; assert(bf_parse(h,sizeof h,64ULL*1024*1024,&g)==BF_UNSUPPORTED);
    puts("geometry tests passed");
    return 0;
}
