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
    u64 REGS0 : 4;
    u64 REGS1 : 4;
    u64 REGS2 : 4;
    u64 REGS3 : 4;
    u64 REGS4 : 4;
    u64 REGS5 : 4;
    u64 REGS6 : 4;
    u64 REGS7 : 4;
    u64 REGS8 : 4;
    u64 REGS9 : 4;
    u64 REGS10 : 4;
    u64 REGS11 : 4;
    u64 REGS12 : 4;
    u64 REGS13 : 4;
    u64 REGS14 : 4;
    u64 REGS15 : 4;
} sceGifTag __attribute__((aligned(16)));

typedef struct {
    u64 FBP : 9;
    u64 FBW : 6;
    u64 PSM : 5;
    u64 p0 : 12;
    u64 DBX : 11;
    u64 DBY : 11;
    u64 p1 : 10;
} sceGsDispFb;

typedef struct {
    u64 FBP : 9;
    u64 p0 : 7;
    u64 FBW : 6;
    u64 p1 : 2;
    u64 PSM : 6;
    u64 p2 : 2;
    u64 FBMSK : 32;
} sceGsFrame;

typedef struct {
    u64 pmode;
    u64 smode2;
    sceGsDispFb dispfb;
    u64 display;
    u64 bgcolor;
} sceGsDispEnv;

typedef struct {
    sceGsFrame frame1;
    u64 frame1addr;
    u64 rest[14];
} sceGsDrawEnv1;

typedef struct {
    u64 r[12];
} sceGsClear;

typedef struct {
    sceGsDispEnv disp[2];
    sceGifTag giftag0;
    sceGsDrawEnv1 draw0;
    sceGsClear clear0;
    sceGifTag giftag1;
    sceGsDrawEnv1 draw1;
    sceGsClear clear1;
} sceGsDBuff;

typedef struct {
    s16 sceGsInterMode;
    s16 sceGsOutMode;
    s16 sceGsFFMode;
    s16 sceGsVersion;
    s32 (*sceGsVSCfunc)(s32);
    s32 sceGsVSCid;
} __attribute__((aligned(16))) sceGsGParam;

sceGsGParam *sceGsGetGParam(void);
void sceGsSetDefDispEnv(sceGsDispEnv *, s16, s16, s16, s16, s16);
s32 sceGsSetDefDrawEnv(sceGsDrawEnv1 *, s16, s16, s16, s16, s16);
void sceGsSetDefClear(sceGsClear *, s16, s16, s16, s16, s16, u8, u8, u8, u8, u32);
s16 sceGszbufaddr(s16, s16, s16);

void sceGsSetDefDBuff(sceGsDBuff *dp, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm, s16 clear) {
    sceGsGParam *gp;
    s32 fbp;
    s16 half;

    gp = sceGsGetGParam();
    sceGsSetDefDispEnv(&dp->disp[0], psm, w, h, 0, 0);
    sceGsSetDefDispEnv(&dp->disp[1], psm, w, h, 0, 0);
    sceGsSetDefDrawEnv(&dp->draw0, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv(&dp->draw1, psm, w, h, ztest, zpsm);
    if (clear) {
        sceGsSetDefClear(&dp->clear0, ztest, 2048 - (w >> 1), 2048 - (h >> 1), w, h, 0, 0, 0, 0, 0);
        sceGsSetDefClear(&dp->clear1, ztest, 2048 - (w >> 1), 2048 - (h >> 1), w, h, 0, 0, 0, 0, 0);
    }
    *(u128 *)&dp->giftag0 = 0;
    *(u128 *)&dp->giftag1 = 0;
    dp->giftag0.NLOOP = clear ? 14 : 8;
    dp->giftag0.EOP = 1;
    dp->giftag0.NREG = 1;
    dp->giftag0.REGS0 = 0xE;
    dp->giftag1.NLOOP = clear ? 14 : 8;
    dp->giftag1.EOP = 1;
    dp->giftag1.NREG = 1;
    dp->giftag1.REGS0 = 0xE;
    fbp = sceGszbufaddr(psm, w, h);
    if ((gp->sceGsInterMode == 1 && gp->sceGsFFMode == 1) || gp->sceGsInterMode == 0) {
        half = fbp >> 1;
        dp->disp[1].dispfb.FBP = half;
        dp->draw0.frame1.FBP = fbp >> 1;
    }
}
