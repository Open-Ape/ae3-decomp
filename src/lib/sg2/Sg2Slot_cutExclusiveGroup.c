#include "common.h"

typedef struct {
    s32 flags;
    s32 pad04[3];
    s32 unk10;
    s32 pad14[2];
    s32 unk1C;
    u8 pad20[0xE8 - 0x20];
} Sg2Voice;

s32 DIntr(void);
s32 EIntr(void);
s32 Sg2Slot_setEnvelope(s32, s32, s32);
extern Sg2Voice D_0074B700[48];
s32 D_0072C650[2];

void Sg2Slot_cutExclusiveGroup(s32 arg0, s32 arg1) {
    s32 i;
    s32 old = DIntr();

    for (i = 0; i < 48; i++) {
        Sg2Voice *v = &D_0074B700[i];
        s32 f = v->flags;
        if (f & 2) continue;
        if (!(f & 1)) continue;
        if (v->unk10 != arg0) continue;
        if (v->unk1C != arg1) continue;
        v->flags = f | 2;
        Sg2Slot_setEnvelope(i, 0, 8);
        D_0072C650[i < 24 ? 0 : 1] |= (i < 24) ? (1 << i) : (1 << (i - 24));
        D_0074B700[i].unk1C = -1;
    }
    if (old) {
        EIntr();
    }
}
