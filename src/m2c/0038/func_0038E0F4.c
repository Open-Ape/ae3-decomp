#include "common.h"
#include "m2c_macros.h"

void func_0038E160(); /* static */

void func_0038E0F4(M2C_UNK *arg0, s32 arg1) {
    s32 i;
    for (i = 0; i < M2C_FIELD(*arg0, u8 *, 4); i++) {
        func_0038E160(arg0, i, arg1);
    }
}
