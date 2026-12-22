#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00189A2C(void *, M2C_UNK);             /* extern */

void func_001A54E8(s32 arg0, s32 arg1, void *arg2) {
    M2C_FIELD(arg2, s8 *, 0x45A) = 0;
    func_00189A2C(arg2, 6);
}
