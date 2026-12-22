#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00221D38();                            /* extern */

void func_00221E40(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 8) = arg1;
    func_00221D38(arg0);
}
