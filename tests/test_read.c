#include "../core/read.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct { uint8_t data[32]; size_t calls; size_t fail_on; } fixture;
static bf_status read_mem(void *ctx,uint64_t off,uint8_t *dst,size_t n) {
    fixture *f=(fixture *)ctx;
    ++f->calls;
    if (f->fail_on==f->calls) return BF_INVALID;
    if (off>sizeof f->data || n>sizeof f->data-(size_t)off) return BF_RANGE;
    memcpy(dst,f->data+(size_t)off,n);
    return BF_OK;
}
int main(void) {
    bf_geometry g={0};
    uint8_t fat[]={255,255,0,3,0,0,255,255};
    uint8_t out[16]={0};
    fixture f={{0},0,0};
    size_t done=0;
    g.cluster_count=3; g.cluster_bytes=4; g.entry_bytes=2; g.fat_bytes=8; g.data_offset=8;
    memcpy(f.data+8,"abcd",4); memcpy(f.data+16,"efgh",4);
    assert(bf_read_file(&g,fat,sizeof fat,1,7,2,out,10,read_mem,&f,&done)==BF_OK);
    assert(done==5 && !memcmp(out,"cdefg",5) && f.calls==2);
    assert(bf_read_file(&g,fat,sizeof fat,1,7,7,out,1,read_mem,&f,&done)==BF_OK && done==0);
    assert(bf_read_file(&g,fat,sizeof fat,1,9,0,out,9,read_mem,&f,&done)==BF_INVALID && done==0);
    f.calls=0; f.fail_on=2;
    assert(bf_read_file(&g,fat,sizeof fat,1,7,0,out,7,read_mem,&f,&done)==BF_INVALID && done==4);
    fat[6]=0; fat[7]=1;
    assert(bf_read_file(&g,fat,sizeof fat,1,7,0,out,7,read_mem,&f,&done)==BF_INVALID && done==0);
    puts("read tests passed");
    return 0;
}
