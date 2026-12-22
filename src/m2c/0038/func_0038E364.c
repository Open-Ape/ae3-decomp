#include "common.h"
#include "m2c_macros.h"

void func_0038E3D0(); /* static */

void func_0038E364(void **arg0, s32 arg1) {
    s32 i;
    for (i = 0; i < M2C_FIELD(*arg0, u8 *, 4); i++) {
        func_0038E3D0(arg0, i, arg1);
    }
}
