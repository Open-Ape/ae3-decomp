#include "common.h"
#include "m2c_macros.h"

s32 *func_00403410();                            /* extern */
s32 func_00403808();                             /* extern */

s32 func_003F9118(s32 arg0) {
    if (func_00403808(arg0) != 0) {
        M2C_FIELD(func_00403410(arg0), s32 *, 0x10) = 1;
    }
    return 0;
}
