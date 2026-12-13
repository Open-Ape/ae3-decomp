#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00362688(s32, s128, M2C_UNK, M2C_UNK, f32); /* extern */
s32 func_0037052C(s32);                             /* extern */

void func_0010D914(void *arg0) {
    void *temp_t6;

    if (!(func_0037052C(M2C_FIELD(arg0, s32 *, 0x70)) & 0xFF)) {
        return;
    }
    temp_t6 = M2C_FIELD(arg0, void **, 0x2C);
    if (temp_t6 == NULL) {
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 0x7C) == 0) {
        return;
    }
    func_00362688(M2C_FIELD(arg0, s32 *, 0x70), M2C_FIELD(temp_t6, s128 *, 0x30), 0x40, 0x40, 1.0f);
}
