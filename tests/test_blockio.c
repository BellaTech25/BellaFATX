#include "../core/blockio.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct { uint8_t data[2048]; unsigned calls, fail_on; } fixture;
static bf_status rd(void *ctx,uint64_t off,uint8_t *dst,size_t n) {
    fixture *f=(fixture *)ctx;
    ++f->calls;
    if (f->calls==f->fail_on) return BF_INVALID;
    if (off%512 || n!=512 || off>sizeof f->data || n>sizeof f->data-(size_t)off) return BF_RANGE;
    memcpy(dst,f->data+(size_t)off,n);
    return BF_OK;
}
int main(void) {
    fixture f={{0},0,0};
    uint8_t scratch[512], out[8];
    bf_block_reader b={rd,&f,sizeof f.data,512,scratch,sizeof scratch};
    bf_partition p={0};
    bf_partition_reader pr={&b,&p};
    memcpy(f.data+510,"abcdefgh",8);
    assert(bf_block_read(&b,510,out,8)==BF_OK && !memcmp(out,"abcdefgh",8) && f.calls==2);
    assert(bf_block_read(&b,2047,out,2)==BF_RANGE && f.calls==2);
    assert(bf_block_read(&b,2048,NULL,0)==BF_OK && f.calls==2);
    p.offset=512; p.length=512;
    assert(bf_partition_read(&pr,0,out,6)==BF_OK && !memcmp(out,"cdefgh",6));
    assert(bf_partition_read(&pr,511,out,2)==BF_RANGE);
    p.length=2048; assert(bf_partition_read(&pr,0,out,1)==BF_RANGE);
    b.sector_bytes=1024; assert(bf_block_read(&b,0,out,1)==BF_UNSUPPORTED);
    b.sector_bytes=512; f.fail_on=f.calls+1;
    assert(bf_block_read(&b,0,out,1)==BF_INVALID);
    puts("block I/O tests passed");
    return 0;
}
