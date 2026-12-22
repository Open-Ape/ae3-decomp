#include "common.h"
#include "m2c_macros.h"

void func_00228FF8(M2C_UNK *arg0, s8 *arg1) {
    s32 i;

    for (i = 0; *arg1 != 0; i++) {
        func_00228DC4(arg0, arg1, i);
        arg1 += 0x30;
    }
}
