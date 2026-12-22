#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017D2D8();                      /* extern */
M2C_UNK func_002764C8();                         /* extern */
M2C_UNK func_00277170();               /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
M2C_UNK func_00278014();                         /* extern */

s32 func_001B9080(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    func_00277170(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg0, s32 *, 0x510), M2C_FIELD((u8 *)var_s0 + (M2C_FIELD(arg0, s32 *, 0x50C) << 3), s32 *, 0x500));
    func_0017D2D8(var_s0 + 0x400);
    func_002764C8(M2C_FIELD(var_s0, s32 *, 0x10));
    func_00278014(M2C_FIELD(var_s0, s32 *, 0x10));
    return 0;
}
