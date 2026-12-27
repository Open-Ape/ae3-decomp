#include "common.h"

extern u8 gameRandom[];
f32 lua_tonumber(s32, s32);
void lua_pushnumber(s32, f32);
s32 Random_nextPositive(void *);

s32 script_get_random(s32 L) {
    s32 n = lua_tonumber(L, 1);
    lua_pushnumber(L, Random_nextPositive(gameRandom) % n);
    return 1;
}
