#include "common.h"

typedef struct {
    u32 data;
    u32 addr;
    s32 size;
    s32 mode;
} SifDmaData;

typedef struct {
    s32 a;
    s32 b;
    s32 size;
} Entry12;

extern void *D_0063F6F0;
extern s32 D_0063F6F4;
extern Entry12 D_0063F6F8[];

void *sceSifAllocSysMemory(s32 type, s32 size, void *addr);
s32 sceSifFreeSysMemory(void *p);
void FlushCache(s32 mode);
s32 sceSifSetDma(SifDmaData *d, s32 n);
s32 sceSifDmaStat(s32 id);
s32 sceSifLoadModuleBuffer(void *p, s32 a, s32 b);

s32 func_001D9B70(u32 data, s32 size, s32 arg2, s32 arg3)
{
    SifDmaData dma;
    s32 id;

    if (D_0063F6F0 == 0) {
        void *tmp;
        s32 max = 0;
        s32 i;

        for (i = 0; i < D_0063F6F4; i++) {
            if (max < D_0063F6F8[i].size)
                max = D_0063F6F8[i].size;
        }
        tmp = sceSifAllocSysMemory(1, 0x20000, 0);
        D_0063F6F0 = sceSifAllocSysMemory(1, max, 0);
        sceSifFreeSysMemory(tmp);
    }
    dma.data = data;
    dma.addr = (u32)D_0063F6F0;
    dma.size = (size + 15) / 16 * 16;
    dma.mode = 0;
    FlushCache(0);
    while (!(id = sceSifSetDma(&dma, 1)))
        ;
    while (sceSifDmaStat(id) >= 0)
        ;
    return sceSifLoadModuleBuffer(D_0063F6F0, arg2, arg3);
}
