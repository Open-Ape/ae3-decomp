#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0027651C(s32, M2C_UNK);                /* extern */

s32 func_00171F68(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x8C4) != 0) {
        func_0027651C(M2C_FIELD(arg0, s32 *, 0x34), 0);
        M2C_FIELD(arg0, s8 *, 0x828) = 0;
    }
    return 0;
}
