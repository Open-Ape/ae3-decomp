#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 pad8;
    s16 unkC;
    s16 unkE;
    s32 unk10;
    s32 unk14;
} Sg2Slot;

extern Sg2Slot D_00746EC0[];

/* Clears the stored reverb and volume settings of both cores of the sound chip while the sound library starts. */
s32 Sg2Reverb_init(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        D_00746EC0[i].unk0 = 0;
        D_00746EC0[i].unk4 = 0;
        D_00746EC0[i].unkC = 0;
        D_00746EC0[i].unkE = 0;
        D_00746EC0[i].unk10 = 0;
        D_00746EC0[i].unk14 = 0;
    }
    return 0;
}
