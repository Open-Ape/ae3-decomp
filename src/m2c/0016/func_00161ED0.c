#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0016DCC4(s32);                         /* extern */

void func_00161ED0(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x324);
    if (temp_t7 != 0) {
        func_0016DCC4(temp_t7);
        M2C_FIELD(arg0, s32 *, 0x324) = 0;
    }
}
