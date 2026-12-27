#include "common.h"
#include "m2c_macros.h"

void Puppet_applyMotions();
typedef struct { s128 a, b; } Name;
s32 Puppet_setMotion(s32, const Name *, s32, s32, f32);
f32 Puppet_getMotionLength();
extern f32 game_pictureTime;
extern const Name D_00704C70;

/* Last step of a berserk attack that caught nobody: plays the rest of a motion for a hurt monkey, probably as a tumble
 * after the leap. */
s32 monkey_BerserkProcess_miss(void *arg0) {
    Name key;
    f32 temp_f0;
    f32 temp_f1;
    s32 temp_s1;
    s32 var_v0;

    temp_s1 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x14);
    if (M2C_FIELD(arg0, f32 *, 0x40) < 0.0f) {
        key = D_00704C70;
        if (Puppet_setMotion(temp_s1, &key, 0, 0, 0.5f) != 0) {
            Puppet_applyMotions(temp_s1);
        }
        temp_f0 = Puppet_getMotionLength(temp_s1, 0, 0);
        M2C_FIELD(arg0, f32 *, 0x40) = 0.5f;
        M2C_FIELD(arg0, f32 *, 0x44) = temp_f0;
    }
    var_v0 = 2;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x40) + game_pictureTime;
    M2C_FIELD(arg0, f32 *, 0x40) = temp_f1;
    if (!(M2C_FIELD(arg0, f32 *, 0x44) <= temp_f1)) {
        var_v0 = 0;
    }
    return var_v0;
}
