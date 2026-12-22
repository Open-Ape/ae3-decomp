#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0033C3E0(s32);                         /* extern */

void func_0058D9E4(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), s32 *, 0x34);
    if (temp_t7 != 0) {
        func_0033C3E0(temp_t7);
    }
}
