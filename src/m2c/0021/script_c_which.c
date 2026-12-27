#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(void *, void *);
s32 OrderWhich_create(void *, s32, s32);
M2C_UNK *lua_tostring();
s32 lua_touserdata();
void lua_pushlightuserdata(s32, s32);

s32 script_c_which(s32 arg0) {
    u8 sp[0x20];
    s32 temp_s1;

    Octaword_fromText(sp, lua_tostring(arg0, 1));
    temp_s1 = lua_touserdata(arg0, 2);
    lua_pushlightuserdata(arg0, OrderWhich_create(sp, temp_s1, lua_touserdata(arg0, 3)));
    return 1;
}
