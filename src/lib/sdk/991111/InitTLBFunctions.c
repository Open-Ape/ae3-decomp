#include "common.h"
typedef struct { s32 a; s32 b; } TlbEntry;
extern TlbEntry D_006A1BC0[];
extern u8 D_006A1840[];
extern s32 D_006A1BB8;
void setup_tlb(s32, s32);
s32 GetEntryAddress_tlb(s32);
s32 Copy_tlb(u32, void *, s32);
void FlushCache(s32);
void InitTLBFunctions(void)
{
    u32 i;
    s32 r;
    setup_tlb(D_006A1BC0[0].a, D_006A1BC0[0].b);
    Copy_tlb(0x80075000, D_006A1840, 0x330);
    FlushCache(0);
    FlushCache(2);
    setup_tlb(D_006A1BC0[1].a, D_006A1BC0[1].b);
    setup_tlb(D_006A1BC0[2].a, D_006A1BC0[2].b);
    for (i = 3; i < 8; i++) {
        r = GetEntryAddress_tlb(D_006A1BC0[i].a);
        setup_tlb(D_006A1BC0[i].a, r);
    }
    D_006A1BB8 = GetEntryAddress_tlb(3);
}
