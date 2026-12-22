#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0024B820(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_0024B830(M2C_UNK *, s32, M2C_UNK);     /* extern */
extern void *D_00649434;
extern M2C_UNK D_006E7500;

void func_004F10B4(void) {
    func_0024B820(&D_006E7500, 0x80000080);
    func_0024B830(&D_006E7500, M2C_FIELD(D_00649434, s32 *, 0x28), 0x80000080);
}
