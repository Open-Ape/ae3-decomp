#include "common.h"
#include "m2c_macros.h"

M2C_UNK Animator_setMotionByName();
void Animator_setFirstTime(void *, f32);

/* Starts the motion with which the eaves go back to their usual place. */
void Eaves_State_out_onFirstPreDraw(void *arg0) {
    M2C_UNK **var_s0;
    void *temp_a1;

    temp_a1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x14);
    var_s0 = M2C_FIELD(M2C_FIELD(temp_a1, void **, 0x64C), M2C_UNK ***, 0xFC);
    Animator_setMotionByName(var_s0, temp_a1 + 0x370);
    Animator_setFirstTime(var_s0, 0.0f);
}
