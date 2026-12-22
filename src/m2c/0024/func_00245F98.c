#include "common.h"
#include "m2c_macros.h"

void *func_0041B800(M2C_UNK);                       /* extern */

void func_00245F98(void **arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = func_0041B800(0x10);
    func_00245D6C(temp_v0, arg1);
    *arg0 = temp_v0;
}
