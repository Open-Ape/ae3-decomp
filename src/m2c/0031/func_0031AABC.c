#include "common.h"
#include "m2c_macros.h"

s32 func_0031A9D8();                        /* extern */
void *func_0036EDAC();     /* extern */
void func_0031A9EC(); /* static */
extern M2C_UNK D_007091F0;
extern M2C_UNK D_00709220;

void func_0031AABC(void **arg0, s32 arg1, s32 arg2, s8 *arg3) {
    void *temp_v0;

    if (*arg0 == NULL) {
        temp_v0 = func_0036EDAC(func_0031A9D8(arg1, arg2), &D_00709220, &D_007091F0);
        *arg0 = temp_v0;
        func_0031A9EC(temp_v0, arg1, arg2);
        func_0031AA50(arg0, arg3);
    }
}
