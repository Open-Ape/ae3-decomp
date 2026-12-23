#include "common.h"

typedef struct {
    u32 psize : 8;
    u32 dsize : 24;
    void *dest;
    s32 cid;
    u32 opt;
} SifCmdHeader;

typedef struct {
    u32 data;
    u32 addr;
    u32 size;
    u32 mode;
} SifDmaTransfer;

typedef struct {
    void *pktbuf;
    void *unused;
    void *iopbuf;
} SifCmdData;

extern SifCmdData D_0076A518;

void sceSifWriteBackDCache(void *, s32);
s32 sceSifSetDma(SifDmaTransfer *, s32);
s32 isceSifSetDma(SifDmaTransfer *, s32);

s32 _sceSifSendCmd(s32 cid, s32 mode, SifCmdHeader *pkt, s32 pktsize, void *src, void *dest, s32 size)
{
    SifDmaTransfer dma[2];
    s32 count;

    if ((u32)(pktsize - 16) > 0x60)
        return 0;

    count = 0;
    if (size > 0) {
        dma[0].data = (u32)src;
        dma[0].addr = (u32)dest;
        dma[0].size = size;
        dma[0].mode = 0;
        pkt->dest = dest;
        pkt->dsize = size;
        count = 1;
        if (mode & 4)
            sceSifWriteBackDCache(src, size);
    } else {
        pkt->dsize = 0;
        pkt->dest = 0;
    }

    pkt->cid = cid;
    pkt->psize = pktsize;
    dma[count].data = (u32)pkt;
    dma[count].addr = (u32)D_0076A518.iopbuf;
    dma[count].size = pktsize;
    dma[count].mode = 0x44;
    sceSifWriteBackDCache(pkt, pktsize);
    count++;

    if (mode & 1)
        return isceSifSetDma(dma, count);
    else
        return sceSifSetDma(dma, count);
}
