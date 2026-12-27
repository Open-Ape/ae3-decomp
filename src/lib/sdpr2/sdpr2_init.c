#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
} SdPr2Slot;

extern SdPr2Slot D_00746218[];

extern void sdpr2_setSurround(s32);
extern void sdpr2_setPairLag(s32);
extern void sdpr2_setDebugOutput(s32);
extern s32 sdpr2_initDriver(s32);
extern s32 sdpr2Pair_register();
extern s32 sdpr2Single_register(void);

/* SDPR2 init: set defaults, reset the 64 slots, then run the three sub-inits. */
s32 sdpr2_init(s32 arg0)
{
    s32 i;

    sdpr2_setSurround(1);
    sdpr2_setPairLag(0);
    sdpr2_setDebugOutput(0);
    for (i = 0; i < 64; i++) {
        D_00746218[i].unk0 = 0;
        D_00746218[i].unk4 = -1;
        D_00746218[i].unk8 = -1;
        D_00746218[i].unkC = 0;
        D_00746218[i].unk10 = 0;
        D_00746218[i].unk14 = 0;
        D_00746218[i].unk18 = 0;
        D_00746218[i].unk1C = 0;
        D_00746218[i].unk20 = 0x1000;
        D_00746218[i].unk24 = 0;
        D_00746218[i].unk28 = 0;
    }
    if (sdpr2_initDriver(arg0) == -1)
        return sdpr2_initDriver(arg0);
    if (sdpr2Pair_register() == -1)
        return sdpr2Pair_register();
    if (sdpr2Single_register() == -1)
        return sdpr2Single_register();
    return 0;
}
