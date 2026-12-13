#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0037A738(void *, f32);                 /* extern */

void func_005BA210(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x140) = (s32) (M2C_FIELD(arg0, s32 *, 0x140) + 1);
    func_0037A738(arg0 + 0x144, 1.0f);
}
