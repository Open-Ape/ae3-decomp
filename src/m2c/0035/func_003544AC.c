#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00349B50(s32, s32);                    /* extern */

void func_003544AC(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x118);
    if (temp_t7 != 0) {
        func_00349B50(M2C_FIELD(arg0, s32 *, 0) + 0x3D0, temp_t7);
    }
}
