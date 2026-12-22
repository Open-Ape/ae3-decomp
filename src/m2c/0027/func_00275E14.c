#include "common.h"
#include "m2c_macros.h"

s32 func_002689F8(s32);                             /* extern */
s32 func_0028598C(s32);                         /* extern */

s32 func_00275E14(void *arg0) {
    return func_0028598C(func_002689F8(M2C_FIELD(arg0, s32 *, 0x1C)));
}
