#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK EntityState_construct_base();
M2C_UNK EntityState_changeTo();
f32 Timer_get();
M2C_UNK Timer_advance(void *, f32);
M2C_UNK *operator_new();
s32 RoundCameraEntity_isPlayerInside();
extern M2C_UNK (*BufferedPosture_vtable)(void *, s128 *);
extern M2C_UNK (*Posture_vtable)(void *, s128 *);
extern M2C_UNK *VWorking_vtable;
extern M2C_UNK D_0071C5D8;

/* Starts the round camera as soon as the player is inside its cylinder, at the earliest after 0.1 seconds. */
void RoundCamera_VWaitingForTouchState_onUpdate(void *arg0) {
    s128 sp[2];
    M2C_UNK *var_s0;
    void *var_s1;

    var_s0 = arg0 + 0x40;
    var_s1 = arg0;
    Timer_advance(var_s0, 1.0f);

    if (0.1f < Timer_get(var_s0)) {
        if (RoundCameraEntity_isPlayerInside(M2C_FIELD(var_s1, void **, 0x14)) != 0) {
            var_s0 = operator_new(0x60);
            Octaword_fromText(sp, &D_0071C5D8);
            EntityState_construct_base(var_s0, sp);
            *var_s0 = &VWorking_vtable;
            EntityState_changeTo(var_s1, var_s0);
        }

    }
}
