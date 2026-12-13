#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378728(s32);                         /* extern */
M2C_UNK func_0037A738(void *, f32);                    /* extern */
M2C_UNK func_005F9078(void *);                      /* extern */

void func_005F8B64(void *arg0) {
    func_0037A738(arg0 + 0x10A4, 1.0f);
    if (M2C_FIELD(arg0, u8 *, 0x10A0) == 0) {
        func_00378728(M2C_FIELD(arg0, s32 *, 0xF8C));
    }
    if (M2C_FIELD(arg0, u8 *, 0x10A0) == 1) {
        func_00378728(M2C_FIELD(arg0, s32 *, 0x10A8));
    }
    func_005F9078(arg0);
}
