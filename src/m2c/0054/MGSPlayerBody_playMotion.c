#include "common.h"
#include "m2c_macros.h"

void Puppet_applyMotions();
s32 Puppet_setMotion(void *, void *, M2C_UNK, M2C_UNK, f32);
void Puppet_setRate(void *, M2C_UNK, f32);
f32 Puppet_getMotionLength();
int strcmp(const char *, const char *);

/* Starts a motion of the player with a speed and returns its length in seconds; does nothing and returns 0 if it is
 * playing already. */
f32 MGSPlayerBody_playMotion(void *arg0, void *arg1, f32 fparg0, f32 fparg1) {
    f32 var_f22;

    var_f22 = 0.0f;
    if (strcmp((const char *)arg0 + 0x1F0, (const char *)arg1) != 0) {
        if (Puppet_setMotion(arg0, arg1, 1, 0, fparg1) != 0) {
            Puppet_applyMotions(arg0);
        }
        var_f22 = Puppet_getMotionLength(arg0, 0, 0);
        if (fparg0 != 1.0f) {
            Puppet_setRate(arg0, 0, fparg0);
            if (fparg0 == 0.0f) {
                var_f22 = 0.0f;
            } else {
                var_f22 /= fparg0;
            }
        }
        M2C_FIELD(arg0, s128 *, 0x1F0) = (s128) M2C_FIELD(arg1, s128 *, 0);
        M2C_FIELD(arg0, s128 *, 0x200) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    }
    return var_f22;
}
