#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(s32);                         /* extern */
extern s32 D_00697D40;

void func_0035C9E4(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x8C);
    if (temp_t7 != 0) {
        func_0041A3B0(temp_t7);
    }
    D_00697D40 -= 1;
}
