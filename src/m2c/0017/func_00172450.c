#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001728F8(void *, M2C_UNK);             /* extern */

void func_00172450(s32 arg0, s32 arg1, void *arg2) {
    func_001728F8(arg2, 3);
    M2C_FIELD(M2C_FIELD(arg2, void **, 0x44), s8 *, 0xCC) = 0;
}
