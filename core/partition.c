#include "partition.h"

static bf_status probe(uint64_t total, uint64_t start, uint64_t length,
    bf_read_at reader, void *ctx, bf_partition *out) {
    uint8_t header[512];
    bf_partition p={0};
    bf_status s;
    if (!reader || !out || total%512) return BF_INVALID;
    if (start>total || length>total-start || length<12288) return BF_RANGE;
    s=reader(ctx,start,header,sizeof header);
    if (s!=BF_OK) return s;
    s=bf_parse(header,sizeof header,length,&p.geometry);
    if (s!=BF_OK) return s;
    p.offset=start; p.length=length;
    *out=p;
    return BF_OK;
}
bf_status bf_probe_retail_content(uint64_t total,bf_read_at reader,void *ctx,bf_partition *out) {
    if (total<BF_RETAIL_CONTENT_OFFSET) return BF_RANGE;
    return probe(total,BF_RETAIL_CONTENT_OFFSET,total-BF_RETAIL_CONTENT_OFFSET,reader,ctx,out);
}
bf_status bf_probe_retail_compat(uint64_t total,bf_read_at reader,void *ctx,bf_partition *out) {
    return probe(total,BF_RETAIL_COMPAT_OFFSET,BF_RETAIL_COMPAT_LENGTH,reader,ctx,out);
}
bf_status bf_partition_translate(const bf_partition *p,uint64_t relative,size_t length,uint64_t *absolute) {
    if (!p || !absolute) return BF_INVALID;
    if (p->offset>UINT64_MAX-p->length || relative>p->length ||
        (uint64_t)length>p->length-relative) return BF_RANGE;
    *absolute=p->offset+relative;
    return BF_OK;
}
