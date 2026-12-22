#include "common.h"
#include "m2c_macros.h"

s32 func_00271710();                                /* extern */
M2C_UNK func_0035AB88();           /* extern */
s32 func_003713F8();                     /* extern */
M2C_UNK *func_003E5C70();               /* extern */
M2C_UNK lua_pushnumber(s32, f32);                   /* extern */

s32 func_006176C8(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    func_0035AB88(sp, func_003E5C70(arg1, 1));
    lua_pushnumber(arg1, (f32) func_003713F8(func_00271710(), sp));
    return 1;
}
