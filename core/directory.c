#include "directory.h"
static uint32_t read_be32(const uint8_t *p) {
    return ((uint32_t)p[0]<<24)|((uint32_t)p[1]<<16)|((uint32_t)p[2]<<8)|p[3];
}
bf_status bf_dir_parse(const bf_geometry *g, const uint8_t *p, size_t n, bf_dirent *out) {
    bf_dirent e={0};
    uint32_t i;
    if (!g || !p || !out || n < BF_DIRENT_BYTES || !g->cluster_count) return BF_INVALID;
    if (p[0]==0xff) { e.kind=BF_DIR_END; *out=e; return BF_OK; }
    if (p[0]==0xe5) { e.kind=BF_DIR_DELETED; *out=e; return BF_OK; }
    if (!p[0] || p[0]>BF_NAME_MAX) return BF_INVALID;
    e.kind=BF_DIR_LIVE; e.name_length=p[0]; e.attributes=p[1];
    for (i=0;i<e.name_length;++i) {
        uint8_t c=p[2+i];
        if (!c || c=='/' || c=='\\') return BF_INVALID;
        e.name[i]=(char)c;
    }
    e.first_cluster=read_be32(p+44); e.file_size=read_be32(p+48);
    if (e.first_cluster>g->cluster_count) return BF_RANGE;
    if (!e.first_cluster && (e.file_size || (e.attributes & 0x10))) return BF_INVALID;
    *out=e;
    return BF_OK;
}
