#include "common.h"
const char *func_0036CCC0(s32, s32, s32);
void lua_gettable(s32, s32);
void lua_newtable(s32);
void lua_pushstring(s32, const char *);
void lua_settable(s32, s32);

void func_0036CE20(s32 *state, const char *name, const char **pairs)
{
    s32 i = 0;
    lua_pushstring(*state, name);
    lua_gettable(*state, -10001);
    lua_newtable(*state);
    while (pairs[i]) {
        lua_pushstring(*state, pairs[i++]);
        lua_pushstring(*state, pairs[i++]);
        lua_settable(*state, 2);
    }
    func_0036CCC0(*state, i / 2, 0);
}
