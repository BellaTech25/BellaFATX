#include "../core/directory.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    bf_geometry g={0};
    bf_dirent e;
    uint8_t p[64]={0};
    g.cluster_count=16;
    p[0]=4; memcpy(p+2,"test",4); p[47]=2; p[51]=10;
    assert(bf_dir_parse(&g,p,sizeof p,&e)==BF_OK);
    assert(e.kind==BF_DIR_LIVE && !strcmp(e.name,"test") && e.first_cluster==2 && e.file_size==10);
    assert(bf_dir_parse(&g,p,63,&e)==BF_INVALID);
    p[47]=17; assert(bf_dir_parse(&g,p,64,&e)==BF_RANGE);
    p[47]=0; assert(bf_dir_parse(&g,p,64,&e)==BF_INVALID);
    p[51]=0; assert(bf_dir_parse(&g,p,64,&e)==BF_OK);
    p[1]=0x10; assert(bf_dir_parse(&g,p,64,&e)==BF_INVALID);
    p[47]=1; p[2]='/'; assert(bf_dir_parse(&g,p,64,&e)==BF_INVALID);
    p[2]='t'; p[0]=43; assert(bf_dir_parse(&g,p,64,&e)==BF_INVALID);
    p[0]=0xe5; assert(bf_dir_parse(&g,p,64,&e)==BF_OK && e.kind==BF_DIR_DELETED);
    p[0]=0xff; assert(bf_dir_parse(&g,p,64,&e)==BF_OK && e.kind==BF_DIR_END);
    puts("directory tests passed");
    return 0;
}
