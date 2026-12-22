#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00349C1C(); /* extern */
M2C_UNK func_00349DF4();       /* extern */
extern M2C_UNK D_0070F3C8;

void func_00338FF8(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x3FA) == 0) {
        func_00349C1C(M2C_FIELD(M2C_FIELD(arg0, void **, 0x58), s32 *, 0x6C) + 0x3D0, &D_0070F3C8, M2C_FIELD(arg0, s128 *, 0x30), 0);
        M2C_FIELD(arg0, u8 *, 0x3FA) = 1U;
    }
    func_00349DF4(M2C_FIELD(M2C_FIELD(arg0, void **, 0x58), s32 *, 0x6C) + 0x3D0, M2C_FIELD(arg0, s128 *, 0x30), 0);
}
