#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00349B2C(s32, M2C_UNK *);              /* extern */
M2C_UNK func_00350994(s32);                         /* extern */
s32 func_003509A0();                                /* extern */
M2C_UNK func_00352CA4(s32);                         /* extern */
extern M2C_UNK D_0070F4B8;

void func_00339514(void *arg0, s32 arg1) {
    if ((func_003509A0() == 2) || (arg1 == 2)) {
        func_00352CA4(arg0 + 0x80);
    }
    func_00350994(arg1);
    func_00349B2C(M2C_FIELD(arg0, s32 *, 0x6C) + 0x3D0, &D_0070F4B8);
}
