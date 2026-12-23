#include "common.h"

extern s32 D_0069A514;
extern s32 D_0069A560;
extern s32 D_0069A520;
extern s32 D_0069A528;
extern s32 D_0069A52C;
extern s32 D_0069A530;
s32 SignalSema(s32);
s32 DeleteSema(s32);
s32 DIntr(void);
s32 EIntr(void);
s32 sceSifRemoveCmdHandler(u32);

void cdvd_exit(void)
{
    s32 intr;

    if (D_0069A514 != 0) {
        D_0069A560 = -1;
        do { SignalSema(D_0069A520); } while (0);
    }
    DeleteSema(D_0069A528);
    DeleteSema(D_0069A52C);
    DeleteSema(D_0069A530);
    DeleteSema(D_0069A520);
    intr = DIntr();
    sceSifRemoveCmdHandler(0x80000012);
    if (intr) {
        EIntr();
    }
}
