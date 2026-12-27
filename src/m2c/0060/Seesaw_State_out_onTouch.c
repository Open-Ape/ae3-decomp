#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK EntityState_construct_base();
M2C_UNK EntityState_changeTo();
s32 entity_existsAndIsPlayer();
M2C_UNK **operator_new();
extern M2C_UNK Seesaw_State_in_vtable;
extern M2C_UNK D_0071B360;

/* Changes to the state in when the player steps on the seesaw. */
void Seesaw_State_out_onTouch(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    M2C_UNK **temp_s0;

    if (entity_existsAndIsPlayer(arg1) != 0) {
        temp_s0 = operator_new(0x40);
        Octaword_fromText(sp, &D_0071B360);
        EntityState_construct_base(temp_s0, sp);
        *temp_s0 = &Seesaw_State_in_vtable;
        EntityState_changeTo(arg0, temp_s0);
    }
}
