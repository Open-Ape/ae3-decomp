#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023C3D8();              /* extern */
M2C_UNK func_0035AB88();              /* extern */

s32 func_00267DD8(void *arg0, s32 arg1, s32 arg2) {
    u8 sp[0x20];
    if (arg2 == 0) {
        func_0035AB88(sp);
        func_0023C3D8(M2C_FIELD(arg0, void **, 0xFC), sp);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xFC), s32 *, 0x50) = 1;
    }
    return 1;
}
