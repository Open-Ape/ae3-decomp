#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023B680();                            /* extern */
s32 func_0023CDB4(void *);                          /* extern */
M2C_UNK func_0023D694(void *, s32, s32);            /* extern */

s32 func_0023CE90(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x59) == 0) {
        func_0023B680(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 8) != 1) {
        func_0023D694(arg0 + 0xC0, M2C_FIELD(arg0, s32 *, 0x70), func_0023CDB4(arg0));
        M2C_FIELD(arg0, s32 *, 8) = 1;
    }
    return M2C_FIELD(arg0, s32 *, 0x70);
}
