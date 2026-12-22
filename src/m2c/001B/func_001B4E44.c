#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00180CD4(s32, M2C_UNK);                /* extern */

s32 func_001B4E44(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    func_00180CD4(M2C_FIELD(arg0, s32 *, 4), 4);
    return 0;
}
