#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0037A738(void *, f32);                 /* extern */

void func_005FCC90(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) (M2C_FIELD(arg0, s32 *, 0x40) + 1);
    func_0037A738(arg0 + 0x44, 1.0f);
}
