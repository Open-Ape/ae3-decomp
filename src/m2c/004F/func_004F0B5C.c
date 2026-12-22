#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002386C0();                            /* extern */
M2C_UNK func_0024B820(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_0024B830(M2C_UNK *, s32, M2C_UNK);     /* extern */
extern void *D_00649434;
extern M2C_UNK D_006E7438;

void func_004F0B5C(void) {
#ifndef VERSION_SCPS_15096
    func_002386C0();
#endif
    func_0024B820(&D_006E7438, 0x80000080);
    func_0024B830(&D_006E7438, M2C_FIELD(D_00649434, s32 *, 0x28), 0x80000080);
}
