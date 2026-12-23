#include "common.h"
#include "m2c_macros.h"
void *func_00280190();
void ***func_00281870();
s32 func_00281994();
void Octaword_fromText(void *, const char *);
f32 lua_tonumber(s32, M2C_UNK);
const char *lua_tostring(s32, int);

s32 script_object_display(s32 arg0) {
    u8 sp[0x20];
    s32 temp_s0;
    s32 temp_s1;

    temp_s1 = func_00281994(func_00281870());
    Octaword_fromText(sp, lua_tostring(arg0, 1));
    temp_s0 = (s32) lua_tonumber(arg0, 2);
    M2C_FIELD(func_00280190(temp_s1, sp), s8 *, 0x30) = (s8) (temp_s0 != 0);
    return 0;
}
