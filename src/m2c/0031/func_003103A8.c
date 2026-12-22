#include "common.h"
#include "m2c_macros.h"

struct Name;
M2C_UNK func_005638F4(s32, s32, s32);               /* extern */

void func_003103A8(void *arg0, s32 arg1) {
    if (arg1 != M2C_FIELD(arg0, s32 *, 0x38)) {
        func_005638F4(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x14), arg1);
        M2C_FIELD(arg0, s32 *, 0x38) = arg1;
    }
}
