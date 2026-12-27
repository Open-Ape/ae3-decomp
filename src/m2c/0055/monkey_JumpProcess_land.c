#include "common.h"
#include "m2c_macros.h"

extern f32 game_pictureTime;

/* Last step of a jump: waits after the touchdown until the landing part of the motion is over. */
s32 monkey_JumpProcess_land(void *arg0) {
    f32 temp_f0;
    s32 var_v0;

    var_v0 = 0;
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x54) + game_pictureTime;
    M2C_FIELD(arg0, f32 *, 0x54) = temp_f0;
    if (!(temp_f0 < ((M2C_FIELD(arg0, f32 *, 0x58) + M2C_FIELD(arg0, f32 *, 0x5C) + M2C_FIELD(arg0, f32 *, 0x60)) - M2C_FIELD(arg0, f32 *, 0x68)))) {
        var_v0 = 2;
    }
    return var_v0;
}
