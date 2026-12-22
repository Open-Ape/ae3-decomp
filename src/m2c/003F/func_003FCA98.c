#include "common.h"
#include "m2c_macros.h"

s32 *func_00403410();                            /* extern */
s32 func_00403808();                             /* extern */

s32 func_003FCA98(s32 arg0) {
    s32 *temp_v0;

    if (func_00403808() != 0) {
        temp_v0 = func_00403410(arg0);
        if (func_00403808(M2C_FIELD(temp_v0, s32 *, 0x10)) != 0) {
            func_003F90D0(M2C_FIELD(temp_v0, s32 *, 0x10));
        }
    }
    return 0;
}
