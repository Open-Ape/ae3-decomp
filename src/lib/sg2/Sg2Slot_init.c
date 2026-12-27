#include "common.h"

s32 Sg2SlotHandle_initAll(void);
s32 Sg2Slot_reset(s32);
s32 Sg2Callbacks_setAt(s32, void *);
void Sg2Slot_update(void);

s32 D_0072C648[2];
s32 D_0072C650[2];
s32 D_0072C658[2];
s32 D_0072C660[2];
s32 D_0072C668[2];
s32 D_0072C670[2];
s32 D_0072C678;
s32 D_0072C67C;
s32 D_0072C680;
s32 D_0072C684;

s32 Sg2Slot_init(void) {
    s32 i;

    Sg2SlotHandle_initAll();
    D_0072C678 = 0;
    D_0072C680 = 2;
    D_0072C684 = 1;
    D_0072C668[1] = 0;
    D_0072C67C = 0;
    D_0072C658[1] = 0;
    D_0072C670[1] = -1;
    D_0072C668[0] = 0;
    D_0072C660[1] = -1;
    D_0072C648[1] = 0;
    D_0072C658[0] = 0;
    D_0072C650[1] = 0xFFFFFF;
    D_0072C650[0] = 0xFFFFFF;
    D_0072C670[0] = -1;
    D_0072C660[0] = -1;
    D_0072C648[0] = 0;
    for (i = 0; i < 0x30; i++) {
        Sg2Slot_reset(i);
    }
    Sg2Callbacks_setAt(3, Sg2Slot_update);
    return 0;
}
