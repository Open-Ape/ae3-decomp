#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4();                                /* extern */
void *func_0016533C(s32);                           /* extern */

void func_0025E7C8(s32 arg0, s32 arg1) {
    void *temp_v0;

    if (func_001651E4(arg0) != 0) {
        temp_v0 = func_0016533C(arg0);
        M2C_FIELD(temp_v0, s32 *, 4) = arg1;
        M2C_FIELD(temp_v0, s32 *, 0) = 2;
        M2C_FIELD(temp_v0, s32 *, 0x14) = 0;
    }
}
