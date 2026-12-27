#include "common.h"

typedef struct Stream {
    s32 base;     /* 0x00 */
    s32 pad04[4];
    s32 unk14;    /* 0x14 */
    s32 pad18[8];
    s32 state;    /* 0x38 */
    u8 start;     /* 0x3C */
    u8 done;      /* 0x3D */
    u8 pad3E[2];
    s32 unk40;    /* 0x40 */
    s32 unk44;    /* 0x44 */
    s32 step;     /* 0x48 */
    s32 remain;   /* 0x4C */
    s32 src;      /* 0x50 */
    s32 iopBuf;   /* 0x54 */
    s32 dst;      /* 0x58 */
    s32 xfer;     /* 0x5C */
    s32 chunk;    /* 0x60 */
} Stream;

extern void *D_006B3EB0;
extern s32 D_00697F10;
extern s32 D_006981D0;
extern s32 D_006981D8;

void *operator_new(s32 size);
s32 Sound_construct(void *p);
s32 Sound_createState(void *p);
s32 Sound_sendToIop(void *p, s32 a, s32 b, s32 c);
s32 sceSifAllocIopHeap(s32 size);
s32 SpuCache_getAddress(s32 a);
s32 sg2_transferIopToSpu(s32 a, s32 b, s32 c);
int sg2_getTransferState(s32 a);
s32 sceSifFreeIopHeap(s32 a);
s32 SoundBdLoader_isIdle(s32 a);

static inline void *getSys(void) {
    void *p;
    if (D_006B3EB0 == 0) {
        p = operator_new(0x34);
        Sound_construct(p);
        D_006B3EB0 = p;
    }
    if (D_00697F10 == 0) {
        Sound_createState(D_006B3EB0);
    }
    return D_006B3EB0;
}

/* Works on the loading of a piece of music, one step per frame: the first part goes to the cache, the rest directly to
 * the sound memory. */
void SpuCache_updateLoad(Stream **arg0) {
    Stream *s = *arg0;

    switch (s->state) {
    case 0xC8:
        s->state = 0xC9;
        break;
    case 0xC9:
        if (s->start) {
            s->start = 0;
            s->state = 0xCA;
        }
        break;
    case 0xCA:
        if (SoundBdLoader_isIdle(D_006981D8)) {
            Sound_sendToIop(getSys(), (*arg0)->unk40, (*arg0)->unk14, (*arg0)->base);
            (*arg0)->state = 0xCB;
            (*arg0)->step = 0;
        }
        break;
    case 0xCB:
        switch (s->step) {
        case 0:
            s->remain = s->unk44 - s->base;
            s->src = s->unk40 + s->base;
            s->iopBuf = sceSifAllocIopHeap(0x10000);
            s = *arg0;
            s->dst = SpuCache_getAddress(D_006981D0) + (*arg0)->base;
            (*arg0)->step = 1;
            break;
        case 1:
            if (s->remain > 0) {
                s->chunk = (0x10000 < s->remain) ? 0x10000 : s->remain;
                Sound_sendToIop(getSys(), (*arg0)->src, (*arg0)->iopBuf, (*arg0)->chunk);
                s = *arg0;
                s->xfer = sg2_transferIopToSpu(s->iopBuf, s->dst, s->chunk);
                (*arg0)->step = 2;
            } else {
                s->step = 3;
            }
            break;
        case 2:
            if (sg2_getTransferState(s->xfer) == 0) {
                Stream *t = *arg0;
                s32 n = t->chunk;
                t->src += n;
                t->dst += n;
                t->remain -= n;
                t->step = 1;
            }
            break;
        case 3:
            sceSifFreeIopHeap(s->iopBuf);
            {
                Stream *t = *arg0;
                t->done = 1;
                t->step = 4;
            }
            break;
        case 4:
            s->state = 0xC8;
            break;
        }
        break;
    }
}
