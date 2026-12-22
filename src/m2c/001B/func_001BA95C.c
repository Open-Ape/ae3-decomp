#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00180CD4(void *, M2C_UNK);             /* extern */
M2C_UNK func_0018B5E8(s32, M2C_UNK);                /* extern */

void func_001BA95C(s32 arg0, s32 arg1, void *arg2) {
    func_0018B5E8(arg2 + 0x620, 2);
    func_00180CD4(arg2, 2);
}
