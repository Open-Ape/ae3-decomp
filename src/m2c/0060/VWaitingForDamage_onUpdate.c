#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK EntityState_construct_base();
M2C_UNK EntityState_changeTo();
void *operator_new();
extern M2C_UNK VProhibitState_vtable;
extern M2C_UNK D_0071BE20;

void VWaitingForDamage_onUpdate(void *arg0) {
    u8 sp[0x20];
    void *temp_s0;

    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), u8 *, 0xE5) != 0) {
        temp_s0 = operator_new(0x50);
        Octaword_fromText(sp, &D_0071BE20);
        EntityState_construct_base(temp_s0, sp);
        M2C_FIELD(temp_s0, s32 *, 0x40) = 0;
        M2C_FIELD(temp_s0, M2C_UNK **, 0) = &VProhibitState_vtable;
        EntityState_changeTo(arg0, temp_s0);
    }
}
