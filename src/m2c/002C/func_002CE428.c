#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002CE3E4(void *, s32, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_0038F5D4(s32, s32, f32);               /* extern */
extern M2C_UNK D_006FC0B0;
extern M2C_UNK D_006FC0C0;

void func_002CE428(s32 arg0, void *arg1) {
    func_002CE3E4(arg1, arg0, &D_006FC0B0, 1);
    func_002CE3E4(arg1 + 0x10, arg0, &D_006FC0C0, 1);
    func_0038F5D4(arg0, M2C_FIELD(arg1, s32 *, 0x10), 1.0f);
}
