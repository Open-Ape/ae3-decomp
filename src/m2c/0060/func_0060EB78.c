#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378728(s32);                         /* extern */
M2C_UNK func_0037A738(void *, f32);                    /* extern */

void func_0060EB78(void *arg0) {
    func_0037A738(arg0 + 0x1B0, 1.0f);
    func_00378728(M2C_FIELD(arg0, s32 *, 0x128));
}
