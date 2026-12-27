#include "common.h"

typedef struct {
    s32 flags;
    s32 pad04[3];
    s32 unk10;
    s32 unk14;
    s32 pad18[3];
    s32 unk24;
    u8 pad28[0xE8 - 0x28];
} Sg2Voice;

s32 DIntr(void);
s32 EIntr(void);
s32 Sg2SlotHandle_fromIndex(s32);
s32 Sg2SlotHandle_isValid(s32);
extern Sg2Voice D_0074B700[48];
/* matching device: follow the other SG2 units for GP-relative common data. */
s32 D_0072C650[2];

void Sg2Slot_releaseEffectNote(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;
    s32 old = DIntr();

    for (i = 0; i < 48; i++) {
        Sg2Voice *v = &D_0074B700[i];
        s32 f;
        if (!Sg2SlotHandle_isValid(Sg2SlotHandle_fromIndex(i))) continue;
        f = v->flags;
        if (f & 2) continue;
        if (!(f & 1)) continue;
        if (v->unk10 != arg0) continue;
        if (v->unk14 != arg1) continue;
        if (v->unk24 != arg2) continue;
        v->flags = (f | 2) & ~8;
        D_0072C650[i < 24 ? 0 : 1] |= (i < 24) ? (1 << i) : (1 << (i - 24));
    }
    if (old) {
        EIntr();
    }
}
