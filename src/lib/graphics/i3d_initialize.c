#include "common.h"

typedef struct DmaChan {
    u32 chcr;
} DmaChan;

void vu0_doNothing(void);
u64 *dmaPacket_addVu1Program(u64 *tag);
u64 *dmaPacket_addVu0Program(u64 *tag);
s32 i3d_flushDataCache(void);
s32 sceGsSyncPath(s32, s32);
DmaChan *sceDmaGetChan(s32);
s32 sceDmaSync(DmaChan *, s32, s32);
s32 sceDmaSend(DmaChan *, void *);

/* EE pipeline/memory barriers (two instructions, no C equivalent), as in the Sony SDK headers. */
#define SYNCP() __asm__ __volatile__("sync.p")
#define SYNC()  __asm__ __volatile__("sync")

#define D_CTRL  (*(volatile u32 *)0x1000E000)
#define D_STAT  (*(volatile u32 *)0x1000E010)
#define D_PCR   (*(volatile u32 *)0x1000E020)
#define D8_CHCR (*(volatile u32 *)0x1000D000)
#define D8_MADR (*(volatile u32 *)0x1000D010)
#define D8_QWC  (*(volatile u32 *)0x1000D020)
#define D8_SADR (*(volatile u32 *)0x1000D080)
#define D9_CHCR (*(volatile u32 *)0x1000D400)
#define D9_MADR (*(volatile u32 *)0x1000D410)
#define D9_QWC  (*(volatile u32 *)0x1000D420)
#define D9_SADR (*(volatile u32 *)0x1000D480)

s32 i3d_initialize(void)
{
    u64 pkt0[32];
    u64 pkt1[32];
    u64 qw[2];
    u64 *p;
    DmaChan *ch0;
    DmaChan *ch1;
    u32 spr = 0x70000000;

    vu0_doNothing();
    D_CTRL |= 2;

    p = dmaPacket_addVu1Program(pkt0);
    p[0] = 0x70000000;
    p[1] = 0;
    i3d_flushDataCache();
    sceGsSyncPath(0, 0);
    ch0 = sceDmaGetChan(1);
    ch0->chcr |= 0x40;
    sceDmaSync(ch0, 0, 0);
    sceDmaSend(ch0, pkt0);
    sceDmaSync(ch0, 0, 0);
    sceGsSyncPath(0, 0);

    p = pkt1;
    p = dmaPacket_addVu0Program(p);
    p[0] = 0x70000000;
    p[1] = 0;
    i3d_flushDataCache();
    sceGsSyncPath(0, 0);
    ch1 = sceDmaGetChan(0);
    ch1->chcr |= 0x40;
    sceDmaSync(ch1, 0, 0);
    sceDmaSend(ch1, pkt1);
    sceDmaSync(ch1, 0, 0);
    sceGsSyncPath(0, 0);

    D_PCR |= 0x300;
    D_STAT = 0x300;
    SYNCP();
    SYNC();

    D8_QWC = 1;
    D8_SADR = spr;
    D8_MADR = (u32)qw;
    D8_CHCR = 0x100;
    D9_QWC = 1;
    D9_SADR = spr;
    D9_MADR = (u32)qw;
    D9_CHCR = 0x100;
    return 0;
}
