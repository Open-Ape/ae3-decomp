#include "common.h"

extern "C" {
typedef struct lua_State lua_State;

s32 lua_gettop(lua_State *);
s32 lua_next(lua_State *, s32);
void lua_pushnil(lua_State *);
void lua_settop(lua_State *, s32);
const char *lua_tostring(lua_State *, s32);
s32 lua_type(lua_State *, s32);
s32 strcmp(const char *, const char *);
f32 lua_tonumber(lua_State *, s32);
void lua_pushlightuserdata(lua_State *, void *);

extern const char D_006E2DF8[];
void *OrderWait_create(f32);

s32 script_c_ctrl_wait(lua_State *L)
{
    f32 scale = 1.0f;
    if (lua_gettop(L) >= 2) {
        lua_pushnil(L);
        while (lua_next(L, 2)) {
            if (lua_type(L, -2) == 4 && !strcmp(lua_tostring(L, -2), D_006E2DF8))
                scale = lua_tonumber(L, -1);
            lua_settop(L, -2);
        }
    }
    lua_pushlightuserdata(L, OrderWait_create(scale));
    return 1;
}
}
