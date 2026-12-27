#include "common.h"

s32 DIntr(void);
s32 EIntr(void);
s32 Sg2Slot_reset(s32 arg0);
s32 Sg2Slot_setType(s32 arg0, s32 arg1);
s32 Sg2SlotHandle_make(s32 arg0);

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad[0xE0];
} Sg2Voice;

extern Sg2Voice D_0074B700[];
extern s32 D_0074E280[];
s32 D_0072C554;

s32 Sg2Slot_takeNextFree(void) {
    s32 ret = -1;
    s32 intr = DIntr();
    s32 i;
    s32 idx;

    for (i = 0; i < 0x30; i++) {
        idx = i + D_0072C554;
        if (idx >= 0x30) {
            idx -= 0x30;
        }
        if (D_0074B700[idx].unk4 == 0) {
            Sg2Slot_reset(idx);
            Sg2Slot_setType(5, idx);
            ret = Sg2SlotHandle_make(idx);
            D_0074E280[idx + 3] = ret;
            D_0072C554 = idx + 1;
            if (D_0072C554 >= 0x30) {
                D_0072C554 = 0;
            }
            break;
        }
    }
    if (intr) {
        EIntr();
    }
    return ret;
}
