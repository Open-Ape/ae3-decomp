#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001892C4(void *, M2C_UNK);             /* extern */
M2C_UNK func_001B010C(s32, s32);                    /* extern */

void func_001B2148(s32 arg0, s32 arg1, void *arg2) {
    func_001B010C(arg2 + 0x10, M2C_FIELD(arg2, s32 *, 0x700));
    if (M2C_FIELD(arg2, s32 *, 0x654) == 0) {
        func_001892C4(arg2, 5);
    }
}
