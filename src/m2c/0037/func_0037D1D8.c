#include "common.h"
#include "m2c_macros.h"

void **func_0041B800();                      /* extern */
M2C_UNK func_005E8308();             /* extern */

void func_0037D1D8(void *arg0, s32 arg1) {
    u8 sp[0x10];
    void **temp_v0;

    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, void ***, 4) = NULL;
    temp_v0 = func_0041B800(0xC);
    func_005E8308(temp_v0, sp);
    M2C_FIELD(arg0, void ***, 4) = temp_v0;
}
