#include "../core/enumerate.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct { uint8_t image[384]; unsigned reads, visits, fail; } fixture;
static bf_status rd(void *ctx,uint64_t off,uint8_t *buf,size_t n) {
    fixture *f=(fixture *)ctx;
    ++f->reads;
    if (off>sizeof f->image || n>sizeof f->image-(size_t)off) return BF_RANGE;
    memcpy(buf,f->image+(size_t)off,n);
    return BF_OK;
}
static bf_status visit(void *ctx,const bf_dirent *e) {
    fixture *f=(fixture *)ctx;
    if (f->fail) return BF_UNSUPPORTED;
    assert(e->kind==BF_DIR_LIVE && e->name_length==1);
    assert(e->name[0]==(char)('a'+f->visits));
    ++f->visits;
    return BF_OK;
}
int main(void) {
    bf_geometry g={0};
    fixture f={{0},0,0,0};
    uint8_t fat[]={255,255,0,3,0,0,255,255};
    uint8_t scratch[128];
    uint64_t visited=0;
    g.cluster_count=3; g.cluster_bytes=128; g.entry_bytes=2; g.fat_bytes=8;
    f.image[0]=1; f.image[2]='a'; f.image[64]=0xe5;
    f.image[256]=1; f.image[258]='b'; f.image[320]=0xff;
    assert(bf_dir_enumerate(&g,fat,sizeof fat,1,scratch,sizeof scratch,rd,&f,visit,&f,&visited)==BF_OK);
    assert(visited==2 && f.reads==2 && f.visits==2);
    f.reads=0; f.visits=0;
    assert(bf_dir_enumerate(&g,fat,sizeof fat,1,scratch,127,rd,&f,visit,&f,&visited)==BF_INVALID && f.reads==0);
    f.fail=1;
    assert(bf_dir_enumerate(&g,fat,sizeof fat,1,scratch,sizeof scratch,rd,&f,visit,&f,&visited)==BF_UNSUPPORTED && visited==0);
    f.fail=0; f.visits=0; f.image[256]=43;
    assert(bf_dir_enumerate(&g,fat,sizeof fat,1,scratch,sizeof scratch,rd,&f,visit,&f,&visited)==BF_INVALID && visited==1);
    fat[6]=0; fat[7]=1; f.reads=0;
    assert(bf_dir_enumerate(&g,fat,sizeof fat,1,scratch,sizeof scratch,rd,&f,visit,&f,&visited)==BF_INVALID && f.reads==0);
    puts("enumeration tests passed");
    return 0;
}
