#include "common.h"
typedef struct {
    s32 chcr; u32 p0[3];
    volatile void *madr; u32 p1[3];
    volatile u32 qwc; u32 p2[3];
    volatile u32 tadr; u32 p3[3];
} sceDmaChan;
void WaitDma(sceDmaChan *d);
u32 CheckAddress(void *addr);
void sceDmaSend(sceDmaChan *d, void *tag)
{
    u32 addr = CheckAddress(tag);
    WaitDma(d);
    if (d->tadr != -1) {
        d->tadr = addr;
    }
    d->qwc = 0;
    d->chcr = (d->chcr & ~0xC) | 0x105;
}
