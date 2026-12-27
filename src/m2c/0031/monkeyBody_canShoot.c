#include "common.h"
#include "m2c_macros.h"

s32 entities_isKindStopped(M2C_UNK);
s32 Puppet_isOnScreen(s32, M2C_UNK);
struct Name;

s32 monkeyBody_canShoot(void *arg0) {
    s32 var_s0;

    var_s0 = 0;
    if (Puppet_isOnScreen(M2C_FIELD(arg0, s32 *, 0x14), 0) != 0) {
        var_s0 = entities_isKindStopped(7) == 0;
    }
    return var_s0;
}
