#include "common.h"
#include "m2c_macros.h"

/* Tells whether two vectors are the same bit for bit. No caller in the game. */
s32 I3dVector_isEqual(void *arg0, void *arg1) {
    s32 var_v0;

    if ((M2C_FIELD(arg0, s64 *, 0) != M2C_FIELD(arg1, s64 *, 0)) || (var_v0 = 1, (M2C_FIELD(arg0, s64 *, 8) != M2C_FIELD(arg1, s64 *, 8)))) {
        var_v0 = 0;
    }
    return var_v0 & 0xFF;
}
