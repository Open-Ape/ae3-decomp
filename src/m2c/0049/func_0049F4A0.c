#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4();                                /* extern */
M2C_UNK func_00165220(s32);                         /* extern */

void func_0049F4A0(s32 arg0) {
    if (func_001651E4(arg0) != 0) {
        func_00165220(arg0);
    }
}
