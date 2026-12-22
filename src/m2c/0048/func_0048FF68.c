#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00104470(void *, M2C_UNK);             /* extern */
M2C_UNK func_0010EFE0(s32, M2C_UNK *);              /* extern */
extern M2C_UNK D_006C32A0;

void func_0048FF68(void *arg0) {
    s32 var_t6;

    var_t6 = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
    }
    if (var_t6 != 0) {
        return;
    }
    func_0010EFE0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006C32A0);
    func_00104470(arg0, 1);
}
