#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00170F80(s32);                         /* extern */
M2C_UNK func_001728F8(void *, M2C_UNK);             /* extern */

void func_00172404(s32 arg0, s32 arg1, void *arg2) {
    func_00170F80(arg2 + 0x10);
    func_001728F8(arg2, 9);
}
