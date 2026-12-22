#include "common.h"
#include "m2c_macros.h"

void **func_00221644();                             /* extern */
M2C_UNK func_0037A788();                         /* extern */
s32 func_0037A8AC();                             /* extern */

void func_005D54D0(void *arg0, s32 arg1) {
    if (func_0037A8AC(arg1) != 0) {
        M2C_FIELD(arg0, s8 *, 0x380) = 1;
        func_0037A788(arg0 + 0x260);
        if (func_00221644() != NULL) {
            M2C_FIELD(arg0, s128 *, 0x2F0) = (s128) M2C_FIELD(func_00221644(), s128 *, 0x30);
        }
    }
}
