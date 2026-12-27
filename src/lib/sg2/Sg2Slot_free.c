#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Slot_reset();
s32 Sg2SlotHandle_isValid();
s32 DIntr();
M2C_UNK EIntr();
u32 Sg2SlotHandle_toIndex();
s32 *Sg2SlotHandle_getSlot();
extern s32 D_0074E280[];

void Sg2Slot_free(s32 arg0) {
    s32 *temp_s1;
    s32 temp_s2;

    temp_s1 = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) == 0) {
        return;
    }
    temp_s2 = DIntr();
    if (M2C_FIELD(temp_s1, s32 *, 4) > 0) {
        M2C_FIELD(temp_s1, s32 *, 4) = 0;
        Sg2Slot_reset(Sg2SlotHandle_toIndex(arg0));
        { s32 *p = &D_0074E280[Sg2SlotHandle_toIndex(arg0)]; p[3] = -1; }
    }
    if (temp_s2 != 0) {
        EIntr();
    }
}
