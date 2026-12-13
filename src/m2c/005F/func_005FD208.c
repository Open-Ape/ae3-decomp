#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378728(s32);                         /* extern */
M2C_UNK func_0037A738(void *, f32);                 /* extern */

void func_005FD208(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s8 *, 0x4F0) = 1;
    func_0037A738(arg0 + 0x44, 1.0f);
    func_0037A738(arg0 + 0x40, 1.0f);
    func_00378728(M2C_FIELD(arg0, s32 *, 0x48));
}
