#include "common.h"
#include "m2c_macros.h"

s32 func_00400900();                             /* extern */
s32 *func_00400920();                            /* static */

void func_003FE658(s32 arg0, s32 arg1) {
    s32 *temp_s1;

    temp_s1 = func_00400920(arg0);
    if (func_00400900(arg0) != 0) {
        M2C_FIELD(temp_s1, s32 *, 0x40) = arg1;
        if ((M2C_FIELD(temp_s1, s32 *, 0x70) != -1) && (M2C_FIELD(temp_s1, s32 *, 0x74) != -1)) {
            M2C_FIELD(temp_s1, s32 *, 0) |= 0x1000;
        }
    }
}
