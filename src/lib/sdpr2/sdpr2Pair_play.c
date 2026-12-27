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

extern s32 sdpr2_findFreeSlot(void);
extern SdPr2Slot *sdpr2_getSlot(s32);
extern void sdpr2Pair_computePan(s32, s32, s32, s32, s32 *, s32 *, s32 *, s32 *);
extern s32 sdpr2_getSurround(void);
extern s32 sdpr2_getPairLag(void);
extern s32 sdpr2Driver_play(s32, s32, s32, s32, s32, s32, s32);
extern s32 sdpr2Driver_stop(s32, s32);
extern s32 sdpr2Driver_setPitch(s32, s32);
extern s32 D_0069C0D8[];


s32 sdpr2Pair_play(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5)
{
    s32 id;
    SdPr2Slot *slot;
    s32 h1, h2;
    s32 x, y, sx, sy;

    id = sdpr2_findFreeSlot();
    if (id == -1)
        return sdpr2_findFreeSlot();
    slot = sdpr2_getSlot(id);
    if (slot == NULL)
        return -1;

    sdpr2Pair_computePan(a3, a4, a5, 0, &x, &y, &sx, &sy);
    if (sdpr2_getSurround() == 0) {
        sx = 1;
        sy = 1;
    }
    h1 = sdpr2Driver_play(a0, a1, a2, x, y, sx, sy);
    if (h1 == -1)
        return sdpr2Driver_play(a0, a1, a2, x, y, sx, sy);

    sdpr2Pair_computePan(a3, a4, a5, 1, &x, &y, &sx, &sy);
    if (sdpr2_getSurround() == 0) {
        sx = 1;
        sy = 1;
    }
    h2 = sdpr2Driver_play(a0, a1, a2, x, y, sx, sy);
    if (h2 == -1) {
        sdpr2Driver_stop(h1, 0);
        return -1;
    }

    {
        f32 v = 4096.0f;
        v *= (f32)D_0069C0D8[sdpr2_getPairLag()];
        sdpr2Driver_setPitch(h2, (s32)(v / 4096.0f));
    }
    slot->unk4 = h1;
    slot->unk8 = h2;
    slot->unkC = 0;
    slot->unk10 = a4;
    slot->unk14 = a4;
    slot->unk18 = a4;
    slot->unk1C = a3;
    slot->unk20 = 0x1000;
    slot->unk24 = a5;
    if (sdpr2_getPairLag() < 2)
        slot->unk28 = 2;
    else
        slot->unk28 = 1;
    return id;
}
