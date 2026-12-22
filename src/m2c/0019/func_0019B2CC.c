#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017C88C(void *, M2C_UNK);             /* extern */
M2C_UNK func_0018B5E8(void *, M2C_UNK);             /* extern */
M2C_UNK func_0020B3F4(void *, s32);                 /* extern */

void func_0019B2CC(void *arg0) {
    s32 temp_t6;
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 4);
    temp_t6 = M2C_FIELD(temp_t7, s32 *, 0x768);
    if (M2C_FIELD(temp_t7, s32 *, 0x770) != temp_t6) {
        func_0020B3F4(temp_t7 + 0x770, temp_t6);
        func_0018B5E8(M2C_FIELD(arg0, void **, 4) + 0x494, 1);
        func_0017C88C(M2C_FIELD(arg0, void **, 4), 3);
    }
}
