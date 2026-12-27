#include "common.h"
#include "m2c_macros.h"

void Puppet_setAngle(s32, f32);
M2C_UNK Puppet_applyMotions(s32);
s32 Puppet_setMotion(s32, s32, M2C_UNK, M2C_UNK, f32);
f32 Puppet_getMotionLength(s32, M2C_UNK, M2C_UNK);
s32 monkey_TurnProcess_chooseMotion();
extern f32 game_pictureTime;

/* Second step of a turn: rotates the monkey evenly while its turn motion plays, and ends exactly at the wanted angle. */
s32 monkey_TurnProcess_turn(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    f32 var_f20;
    s32 var_s1;
    s32 var_v0;
    void *var_s0;

    var_s0 = arg0;
    var_f20 = 0.0f;
    var_s1 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x14);
    if (M2C_FIELD(arg0, f32 *, 0x5C) < 0.0f) {
        if (Puppet_setMotion(var_s1, monkey_TurnProcess_chooseMotion(arg0), 0, 0, 0.0f) != 0) {
            Puppet_applyMotions(var_s1);
        }
        temp_f0 = Puppet_getMotionLength(var_s1, 0, 0);
        M2C_FIELD(var_s0, f32 *, 0x5C) = 0.0f;
        M2C_FIELD(var_s0, f32 *, 0x60) = temp_f0;
    }
    temp_f2 = M2C_FIELD(var_s0, f32 *, 0x60);
    temp_f0_2 = M2C_FIELD(var_s0, f32 *, 0x5C) + game_pictureTime;
    M2C_FIELD(var_s0, f32 *, 0x5C) = temp_f0_2;
    if (temp_f0_2 < temp_f2) {
        Puppet_setAngle(var_s1, M2C_FIELD(var_s0, f32 *, 0x50) + ((temp_f0_2 / temp_f2) * M2C_FIELD(var_s0, f32 *, 0x58)));
        var_v0 = 0;
    } else {
        Puppet_setAngle(var_s1, M2C_FIELD(var_s0, f32 *, 0x54));
        var_v0 = 2;
    }
    return var_v0;
}
