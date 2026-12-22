#include "common.h"
#include "m2c_macros.h"

u8 func_00268D10(s32, s32, u8);                    /* extern */

s32 func_002767B8(void *arg0, s32 arg1, s32 arg2) {
    return func_00268D10(M2C_FIELD(arg0, s32 *, 0x1C), arg1, arg2);
}
