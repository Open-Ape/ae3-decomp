#include "common.h"
#include "m2c_macros.h"

f32 func_0037F96C(s32);                             /* extern */
M2C_UNK func_0037FAF0(s32, f32);                    /* extern */

void func_005EEC78(void *arg0) {
    func_0037FAF0(M2C_FIELD(arg0, s32 *, 0x14), func_0037F96C(M2C_FIELD(arg0, s32 *, 0x14)));
}
