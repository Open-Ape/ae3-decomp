#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00315C78();         /* extern */
s32 func_00315DF0();                          /* extern */

s32 func_005743D0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x34) == 0) {
        s32 t = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x14);
        M2C_FIELD(arg0, u8 *, 0x34) = 1;
        func_00315C78((u8 *)arg0 + 0x30, t, (u8 *)arg0 + 0x10);
    }
    return (func_00315DF0((u8 *)arg0 + 0x30) != 0) ? 0 : 2;
}
