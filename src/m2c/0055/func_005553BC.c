#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0024B820(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_002812C8(s32);                         /* extern */
s32 func_00281870();                                /* extern */
s32 func_00281994(s32);                             /* extern */
M2C_UNK func_002906FC();                            /* extern */
extern M2C_UNK D_00702DB0;

void func_005553BC(void) {
    func_0024B820(&D_00702DB0, 0x80000080);
    func_002906FC();
    func_002812C8(func_00281994(func_00281870()));
}
