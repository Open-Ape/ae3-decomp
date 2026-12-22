#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001892C4(void *, M2C_UNK);             /* extern */

void func_001B2C98(s32 arg0, s32 arg1, void *arg2) {
    M2C_FIELD(arg2, s8 *, 0x713) = 0;
    M2C_FIELD(arg2, s32 *, 0x6FC) = 0;
    func_001892C4(arg2, 5);
}
