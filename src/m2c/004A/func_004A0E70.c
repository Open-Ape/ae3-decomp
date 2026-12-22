#include "common.h"
#include "m2c_macros.h"

s32 func_004A212C();              /* static */

s32 func_004A0E70(s8 **arg0, s8 *arg1) {
    s32 i;
    for (i = 0; arg0[i] != NULL; i++) {
        if (func_004A212C(arg0[i], arg1) != 0) {
            return i;
        }
    }
    return -1;
}
