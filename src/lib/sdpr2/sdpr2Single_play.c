#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
} SdPr2Slot;

extern s32 sdpr2_findFreeSlot(void);
extern SdPr2Slot *sdpr2_getSlot(s32);
extern void sdpr2_computePan(s32, s32, s32 *, s32 *, s32 *, s32 *);
extern s32 sdpr2_getSurround(void);
extern s32 sdpr2Driver_play(s32, s32, s32, s32, s32, s32, s32);

s32 sdpr2Single_play(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4)
{
    s32 x, y, sx, sy;
    s32 id;
    SdPr2Slot *slot;
    s32 r;

    id = sdpr2_findFreeSlot();
    if (id == -1)
        return sdpr2_findFreeSlot();
    slot = sdpr2_getSlot(id);
    if (slot == NULL)
        return -1;
    sdpr2_computePan(a3, a4, &x, &y, &sx, &sy);
    if (sdpr2_getSurround() == 0) {
        sx = 1;
        sy = 1;
    }
    r = sdpr2Driver_play(a0, a1, a2, x, y, sx, sy);
    if (r == -1)
        return sdpr2Driver_play(a0, a1, a2, x, y, sx, sy);
    slot->f4 = r;
    slot->f8 = -1;
    slot->fC = 0;
    slot->f10 = a4;
    slot->f14 = a4;
    slot->f18 = a4;
    slot->f1C = a3;
    slot->f20 = 0x1000;
    slot->f24 = 0x80;
    slot->f28 = 0;
    return id;
}
