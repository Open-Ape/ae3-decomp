#include "common.h"

typedef struct {
    u64 NLOOP : 15;
    u64 EOP : 1;
    u64 pad16 : 16;
    u64 id : 14;
    u64 PRE : 1;
    u64 PRIM : 11;
    u64 FLG : 2;
    u64 NREG : 4;
    u64 REGS;
} sceGifTag;

void scePrintf(const char *, ...);
extern char D_00727BF8[];

#define D2_CHCR ((volatile u32 *)0x1000A000)
#define D2_MADR ((volatile u32 *)0x1000A010)
#define D2_QWC  ((volatile u32 *)0x1000A020)

s32 sceGsPutDrawEnv(sceGifTag *giftag)
{
    u32 i = 0;

    while (*D2_CHCR & 0x100) {
        if (i++ > 0x1000000) {
            scePrintf(D_00727BF8);
            return -1;
        }
    }
    *D2_QWC = (s32)giftag->NLOOP + 1;
    if (((u32)giftag & 0x70000000) == 0x70000000) {
        *D2_MADR = ((u32)giftag & 0x0FFFFFFF) | 0x80000000;
    } else {
        *D2_MADR = (u32)giftag & 0x0FFFFFFF;
    }
    *D2_CHCR = 0x101;
    return 0;
}
