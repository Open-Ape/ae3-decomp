#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK EntityState_construct_base();
M2C_UNK EntityState_changeTo();
M2C_UNK ***operator_new();
extern f32 game_pictureTime;
extern M2C_UNK (*BufferedPosture_vtable)(void *, s128 *);
extern M2C_UNK (*Posture_vtable)(void *, s128 *);
extern M2C_UNK *VWaitingForDamage_vtable;
extern M2C_UNK D_0071BE30;

void VProhibitState_onUpdate(void *arg0) {
    u8 sp[0x20];
    M2C_UNK ***temp_s0;
    f32 temp_f0;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0x40) + game_pictureTime;
    M2C_FIELD(arg0, f32 *, 0x40) = temp_f0;
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), f32 *, 0xE8) < temp_f0) {
        temp_s0 = operator_new(0x40);
        Octaword_fromText(sp, &D_0071BE30);
        EntityState_construct_base(temp_s0, sp);
        *temp_s0 = &VWaitingForDamage_vtable;
        EntityState_changeTo(arg0, temp_s0);
    }
}
