#include "common.h"
#include "m2c_macros.h"

void *func_0041B800(M2C_UNK);                       /* extern */
M2C_UNK func_00518AA8(void *, s32);                 /* extern */

void func_00272294(void **arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = func_0041B800(8);
    func_00518AA8(temp_v0, arg1);
    *arg0 = temp_v0;
}
