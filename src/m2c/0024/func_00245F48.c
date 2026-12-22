#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00245D6C(void *, s32);                 /* extern */
void *func_0041B800(M2C_UNK);                       /* extern */

void func_00245F48(void **arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = func_0041B800(0x10);
    func_00245D6C(temp_v0, arg1);
    *arg0 = temp_v0;
}
