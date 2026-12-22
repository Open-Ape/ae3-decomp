#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0024B820(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_0024B830(M2C_UNK *, s32, M2C_UNK);     /* extern */
extern void *D_00649434;
extern M2C_UNK D_006E0400;

void func_004DE59C(void) {
    func_0024B820(&D_006E0400, 0x80000080);
    func_0024B830(&D_006E0400, M2C_FIELD(D_00649434, s32 *, 0x28), 0x80000080);
}
