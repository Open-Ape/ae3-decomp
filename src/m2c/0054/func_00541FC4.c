#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00626FB0();                            /* extern */

void func_00541FC4(void *arg0, void *arg1) {
    func_00626FB0(arg0, arg1);
    M2C_FIELD(arg0, s32 *, 4) = (s32) M2C_FIELD(arg1, s32 *, 4);
}
