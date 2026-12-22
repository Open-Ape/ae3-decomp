#include "common.h"
#include "m2c_macros.h"

s32 *func_0036EDAC();      /* extern */
M2C_UNK func_0036EDE8();                       /* extern */
u32 func_003D1888();                 /* extern */
M2C_UNK func_003D2F78();                      /* extern */
M2C_UNK func_0042B16C();             /* extern */
extern M2C_UNK *D_00698218;
extern M2C_UNK D_00715580;
extern M2C_UNK D_007155D8;
extern M2C_UNK D_007155E0;

s32 func_0036CB84(void *arg0, s32 arg1) {
    s32 *temp_v0;
    s32 var_v0;

    temp_v0 = func_0036EDAC(M2C_FIELD(arg0, s32 *, 4), &D_007155D8, &D_007155E0);
    func_0042B16C(temp_v0, M2C_FIELD(arg0, u32 *, 0), M2C_FIELD(arg0, s32 *, 4));
    M2C_FIELD(arg0, u32 *, 0) = (u32) temp_v0;
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) (arg1 - M2C_FIELD(arg0, s32 *, 0x18));
    if (func_003D1888(arg0, 2) >= 2U) {
        D_00698218 = &D_00715580;
        func_0036EDE8(temp_v0);
        var_v0 = 0;
    } else {
        func_003D2F78(arg0);
        func_0036EDE8(temp_v0);
        var_v0 = 1;
    }
    return var_v0;
}
