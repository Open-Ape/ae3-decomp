#include "common.h"

extern u8 D_00698E48[];
f32 lua_tonumber(s32, s32);
void lua_pushnumber(s32, f32);
s32 func_0036F4AC(void *);

s32 script_get_random(s32 L) {
    s32 n = lua_tonumber(L, 1);
    lua_pushnumber(L, func_0036F4AC(D_00698E48) % n);
    return 1;
}
