#include "common.h"
#include "m2c_macros.h"

s32 func_00271710();
M2C_UNK Octaword_fromText();
s32 func_003713F8();
M2C_UNK *func_003E5C70();
M2C_UNK lua_pushnumber(s32, f32);

s32 script_stage_var_get_int(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    Octaword_fromText(sp, func_003E5C70(arg1, 1));
    lua_pushnumber(arg1, (f32) func_003713F8(func_00271710(), sp));
    return 1;
}
