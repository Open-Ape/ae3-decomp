#include "common.h"
#include "m2c_macros.h"

f32 Tween_update(void *);
M2C_UNK ModelHolder_runUpdate(s32);
void *PlayerBody_getMotion(void *);
M2C_UNK Mover_shake(void *);
extern f32 D_00697000;

void PlayerBody_updateHitStop(void *arg0) {
    f32 *var_s2;
    f32 var_f20;
    s32 temp_t7;
    void *var_s1;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = var_s0 + 0x7D4;
    var_s2 = &D_00697000;
    var_f20 = M2C_FIELD(arg0, f32 *, 0x7E0);
    var_f20 -= 0.8f;
    var_f20 *= 0.2f;
    Mover_shake(arg0 + 0x10);
    M2C_FIELD(PlayerBody_getMotion(var_s0), f32 *, 0xC) = (f32) (D_00697000 * var_f20);
    ModelHolder_runUpdate(M2C_FIELD(var_s0, s32 *, 0x2E4));
    Tween_update(var_s1);
    temp_t7 = M2C_FIELD(var_s0, s32 *, 0x7D0) - 1;
    M2C_FIELD(var_s0, s32 *, 0x7D0) = temp_t7;
    if (temp_t7 == 0) {
        M2C_FIELD(PlayerBody_getMotion(var_s0), f32 *, 0xC) = (f32) D_00697000;
    }
}
