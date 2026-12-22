#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004A0F30();                            /* extern */

void func_004A356C(void **arg0, s32 arg1, void **arg2) {
    if (M2C_FIELD(*arg2, s32 (**)(void **), 0x14)(arg2) != 0) {
        M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
        func_004A0F30();
    }
}
