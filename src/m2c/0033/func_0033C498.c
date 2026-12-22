#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0033AAEC(s32);                         /* extern */
M2C_UNK func_00354CE8(s32);                         /* extern */

void func_0033C498(void *arg0) {
    s32 temp_t7;
    s32 temp_t7_2;

    temp_t7 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_t7 != 0) {
        func_00354CE8(temp_t7);
    }
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_t7_2 != 0) {
        func_0033AAEC(temp_t7_2);
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 0x10)(arg0);
}
