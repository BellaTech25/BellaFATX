#include "blockio.h"

bf_status bf_block_read(const bf_block_reader *b,uint64_t offset,uint8_t *dst,size_t length) {
    size_t sector, within, take, i;
    uint64_t aligned;
    bf_status s;
    if (!b || !b->read_aligned || (!dst && length)) return BF_INVALID;
    sector=b->sector_bytes;
    if (sector!=512 && sector!=4096) return BF_UNSUPPORTED;
    if (!b->scratch || b->scratch_bytes<sector || b->device_bytes%sector) return BF_INVALID;
    if (offset>b->device_bytes || (uint64_t)length>b->device_bytes-offset) return BF_RANGE;
    while (length) {
        within=(size_t)(offset%sector);
        aligned=offset-within;
        take=sector-within;
        if (take>length) take=length;
        s=b->read_aligned(b->context,aligned,b->scratch,sector);
        if (s!=BF_OK) return s;
        for (i=0;i<take;++i) dst[i]=b->scratch[within+i];
        dst+=take;
        offset+=take;
        length-=take;
    }
    return BF_OK;
}
bf_status bf_partition_read(void *context,uint64_t offset,uint8_t *dst,size_t length) {
    const bf_partition_reader *p=(const bf_partition_reader *)context;
    uint64_t absolute;
    bf_status s;
    if (!p || !p->device || !p->partition) return BF_INVALID;
    if (p->partition->offset>p->device->device_bytes ||
        p->partition->length>p->device->device_bytes-p->partition->offset) return BF_RANGE;
    s=bf_partition_translate(p->partition,offset,length,&absolute);
    if (s!=BF_OK) return s;
    return bf_block_read(p->device,absolute,dst,length);
}
