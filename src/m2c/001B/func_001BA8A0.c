#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00180CD4(void *, M2C_UNK);             /* extern */

void func_001BA8A0(s32 arg0, s32 arg1, void *arg2) {
    M2C_FIELD(arg2, s8 *, 0x6ED) = 0;
    func_00180CD4(arg2, 9);
}
