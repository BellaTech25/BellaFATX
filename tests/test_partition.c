#include "../core/partition.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct { uint64_t expected; unsigned calls; int bad; } fixture;
static bf_status rd(void *ctx,uint64_t off,uint8_t *buf,size_t n) {
    fixture *f=(fixture *)ctx;
    ++f->calls;
    if (off!=f->expected || n!=512) return BF_RANGE;
    memset(buf,0,n);
    memcpy(buf,f->bad?"BAD!":"XTAF",4);
    buf[11]=32; buf[15]=1;
    return BF_OK;
}
int main(void) {
    fixture f={BF_RETAIL_CONTENT_OFFSET,0,0};
    bf_partition p;
    uint64_t absolute;
    uint64_t total=BF_RETAIL_CONTENT_OFFSET+64*UINT64_C(1024)*1024;
    assert(bf_probe_retail_content(total,rd,&f,&p)==BF_OK);
    assert(p.offset==BF_RETAIL_CONTENT_OFFSET && p.length==64*UINT64_C(1024)*1024);
    assert(bf_partition_translate(&p,4096,512,&absolute)==BF_OK && absolute==p.offset+4096);
    assert(bf_partition_translate(&p,p.length-1,2,&absolute)==BF_RANGE);
    assert(bf_probe_retail_content(BF_RETAIL_CONTENT_OFFSET-512,rd,&f,&p)==BF_RANGE && f.calls==1);
    f.bad=1;
    assert(bf_probe_retail_content(total,rd,&f,&p)==BF_UNSUPPORTED);
    f.bad=0; f.expected=BF_RETAIL_COMPAT_OFFSET;
    assert(bf_probe_retail_compat(total,rd,&f,&p)==BF_OK && p.length==BF_RETAIL_COMPAT_LENGTH);
    assert(bf_probe_retail_compat(BF_RETAIL_COMPAT_OFFSET+512,rd,&f,&p)==BF_RANGE);
    p.offset=UINT64_MAX; p.length=512;
    assert(bf_partition_translate(&p,0,1,&absolute)==BF_RANGE);
    puts("partition tests passed");
    return 0;
}
