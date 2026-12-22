#include "common.h"
#include "m2c_macros.h"

s32 func_0057EF3C(s32, void *, s32, s32);           /* extern */

void func_0057E924(void *arg0, s32 arg1) {
    if (func_0057EF3C(arg0 + 8, arg0, arg0 + 0x10, arg1) != 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x52) = 0;
    }
}
