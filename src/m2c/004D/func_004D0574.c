#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00255838();                            /* extern */
M2C_UNK func_0036EE10();                            /* extern */
extern M2C_UNK D_006A5AE8;
extern M2C_UNK D_006AD878;

void func_004D0574(M2C_UNK **arg0) {
    *arg0 = &D_006AD878;
    func_00255838();
    func_0036EE10();
    *arg0 = &D_006A5AE8;
}
