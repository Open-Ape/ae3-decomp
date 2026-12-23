#include "common.h"

typedef struct {
    s32 currentCount;
    s32 maxCount;
    s32 initCount;
    s32 numWaitThreads;
    u32 attr;
    u32 option;
} SemaParam;

s32 CreateSema(SemaParam *);

extern volatile s32 D_0069A520;
extern volatile s32 D_0069A528;
extern volatile s32 D_0069A52C;
extern volatile s32 D_0069A530;
extern volatile s32 D_0069A534;
extern char D_00721890[];
extern char D_007218A0[];
extern char D_007218B0[];
extern char D_007218C0[];
void cmd_sem_init(void)
{
    SemaParam sp;

    if (D_0069A528 == -1 || D_0069A52C == -1 || D_0069A530 == -1) {
        sp.initCount = 1;
        sp.maxCount = 1;
        sp.option = (u32)D_00721890;
        D_0069A528 = CreateSema(&sp);
        sp.option = (u32)D_007218A0;
        D_0069A52C = CreateSema(&sp);
        sp.option = (u32)D_007218B0;
        D_0069A530 = CreateSema(&sp);
        sp.option = (u32)D_007218C0;
        sp.initCount = 0;
        D_0069A520 = CreateSema(&sp);
        D_0069A534 = 0;
    }
}
