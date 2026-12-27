#include "common.h"

extern s32 D_00746EF0[48];

s32 Sg2Slot_allocate(s32);
s32 Sg2SlotHandle_toIndex(s32);
s32 Sg2Slot_reserve(s32, s32);

s32 Sg2ExSt_reserveVoices(s32 arg0, s32 count) {
    s32 n;
    s32 i;
    s32 id;

    arg0 = arg0 != 0;
    n = 0;
    for (i = 0; i < count; i++) {
        id = Sg2SlotHandle_toIndex(Sg2Slot_allocate(arg0));
        if (id != -1) {
            n++;
            Sg2Slot_reserve(3, id);
            D_00746EF0[id] = 1;
        }
    }
    return n;
}
