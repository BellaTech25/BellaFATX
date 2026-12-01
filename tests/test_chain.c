#include "../core/chain.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    bf_geometry g={0};
    uint8_t fat[]={255,255,0,2,0,3,255,255,0,0};
    uint64_t count=0;
    g.cluster_count=4; g.entry_bytes=2; g.cluster_bytes=4096; g.fat_bytes=4096;
    assert(bf_chain_length(&g,fat,sizeof fat,1,&count)==BF_OK && count==3);
    assert(bf_chain_length(&g,fat,sizeof fat,3,&count)==BF_OK && count==1);
    assert(bf_chain_length(&g,fat,sizeof fat,4,&count)==BF_INVALID);
    assert(bf_chain_length(&g,fat,sizeof fat-1,1,&count)==BF_RANGE);
    fat[6]=0; fat[7]=1;
    assert(bf_chain_length(&g,fat,sizeof fat,1,&count)==BF_INVALID);
    fat[7]=5;
    assert(bf_chain_length(&g,fat,sizeof fat,1,&count)==BF_INVALID);
    fat[3]=1;
    assert(bf_chain_length(&g,fat,sizeof fat,1,&count)==BF_INVALID);
    puts("chain tests passed");
    return 0;
}
