#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK EntityState_construct_base();
M2C_UNK EntityState_changeTo();
M2C_UNK Timer_set(void *, f32);
M2C_UNK *operator_new();
extern M2C_UNK (*BufferedPosture_vtable)(void *, s128 *);
extern M2C_UNK (*Posture_vtable)(void *, s128 *);
extern M2C_UNK *VThrowingState_vtable;
extern M2C_UNK D_0071C248;

/* Lets the rope go loose, by changing to the throwing state, once the rope has been told to disappear. */
void Rope_VWaitingForTouchState_onUpdate(void *arg0) {
    s128 sp[2];
    M2C_UNK *var_s0;
    f32 var_f20;
    void *var_s1;

    var_s1 = arg0;
    if (M2C_FIELD(M2C_FIELD(var_s1, void **, 0x14), u8 *, 0x4B8) != 0) {
        var_f20 = 0.0f;
        var_s0 = operator_new(0x50);
        Octaword_fromText(sp, &D_0071C248);
        EntityState_construct_base(var_s0, sp);
        M2C_FIELD(var_s0, M2C_UNK **, 0) = &VThrowingState_vtable;
        Timer_set((s128 *) ((u8 *)var_s0 + 0x40), 0.0f);
        Timer_set((s128 *) ((u8 *)var_s0 + 0x44), 0.0f);
        M2C_FIELD(var_s0, s8 *, 0x48) = 0;
        EntityState_changeTo(var_s1, var_s0);
    }
}
