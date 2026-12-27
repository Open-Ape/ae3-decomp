#include "common.h"
#include "m2c_macros.h"

void Puppet_applyMotions();
typedef struct { s128 a, b; } Name;
s32 Puppet_setMotion(s32, const Name *, s32, s32, f32);
f32 Puppet_getMotionLength();
extern const f32 game_pictureTime;
extern const Name D_006FBEC0;

/* Lets the hero take up the radio at the start of a call; returns 1 when the motion is over. */
s32 mgsCodecScreen_playStartMotion(void *arg0) {
    Name key;
    f32 temp_f0;
    f32 temp_f1;
    s32 temp_s1;
    s32 var_v0;

    f32 zero = 0.0f;
    if (M2C_FIELD(arg0, f32 *, 0x2B4) == zero) {
        temp_s1 = M2C_FIELD(arg0, s32 *, 0x298);
        key = D_006FBEC0;
        if (Puppet_setMotion(temp_s1, &key, 0, 0, zero) != 0) {
            Puppet_applyMotions(temp_s1);
        }
        temp_f0 = Puppet_getMotionLength(temp_s1, 0, 0);
        /* matching device: retain the initial store before the decrement. */
        M2C_FIELD(arg0, volatile f32 *, 0x2B8) = temp_f0;
        M2C_FIELD(arg0, f32 *, 0x2B8) = temp_f0 - game_pictureTime;
    }
    var_v0 = 1;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x2B4) + game_pictureTime;
    M2C_FIELD(arg0, f32 *, 0x2B4) = temp_f1;
    if (!(M2C_FIELD(arg0, f32 *, 0x2B8) <= temp_f1)) {
        var_v0 = 0;
    }
    return var_v0;
}
