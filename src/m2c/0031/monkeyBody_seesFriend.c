#include "common.h"
#include "m2c_macros.h"

struct Name;
s32 senses_seesFriend(s32);

s32 monkeyBody_seesFriend(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(arg0, s32 *, 0x40) == 0) {
        var_v0 = senses_seesFriend(M2C_FIELD(arg0, s32 *, 0x20));
    }
    return var_v0;
}
