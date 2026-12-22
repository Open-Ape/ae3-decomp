#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00189A2C(void *, M2C_UNK);             /* extern */

void func_001A5470(s32 arg0, s32 arg1, void *arg2) {
    func_00189A2C(arg2, 4);
    M2C_FIELD(M2C_FIELD(arg2, void **, 0x20), s8 *, 0xCC) = 0;
}
