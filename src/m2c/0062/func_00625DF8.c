#include "common.h"
#include "m2c_macros.h"

void **func_00417998();                    /* extern */
s32 func_006224A0();                       /* extern */
s32 func_00622510();                       /* extern */
s32 func_006226D0();                       /* extern */
s32 func_00622740();                       /* extern */
s32 func_006227B0();                       /* extern */

void func_00625DF8(void *arg0, M2C_UNK *arg1) {
    if (func_006226D0(arg1) != 0) {
        M2C_FIELD(arg0, void ***, 0xC8) = func_00417998(arg1);
    } else {
        M2C_FIELD(arg0, void ***, 0xC8) = NULL;
    }
    if (func_00622740(arg1) != 0) {
        M2C_FIELD(arg0, s32 *, 0xCC) = func_006224A0(arg1);
    } else {
        M2C_FIELD(arg0, s32 *, 0xCC) = 0;
    }
    if (func_006227B0(arg1) != 0) {
        M2C_FIELD(arg0, s32 *, 0xD0) = func_00622510(arg1);
    } else {
        M2C_FIELD(arg0, s32 *, 0xD0) = 0;
    }
}
