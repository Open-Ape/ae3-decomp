#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0037A598(); /* extern */
s32 func_0037A7AC();                                /* extern */
extern M2C_UNK D_00718028;

void func_005D6F30(void *arg0) {
    if (func_0037A7AC() != 0) {
        func_0037A598(M2C_FIELD(arg0, s128 *, 0x30), &D_00718028, arg0 + 0x10);
    }
}
