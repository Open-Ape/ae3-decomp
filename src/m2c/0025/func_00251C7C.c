#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0024E5BC(s32, s32);                    /* extern */
s32 func_00251BC8();                                /* extern */

s32 func_00251C7C(void *arg0, s32 arg1) {
    if (func_00251BC8(arg0) != 0) {
        func_0024E5BC(M2C_FIELD(arg0, s32 *, 0x10), arg1);
    }
    return 0;
}
