#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0037A738(void *, f32);                    /* extern */
M2C_UNK func_0037FAF0(s32, f32);                    /* extern */

void func_005EF2A8(void *arg0) {
    func_0037A738(arg0 + 0x40, 1.0f);
    func_0037FAF0(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0x14), M2C_FIELD(arg0, f32 *, 0x40));
}
