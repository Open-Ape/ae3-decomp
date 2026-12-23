#include "common.h"
#include "m2c_macros.h"

typedef struct lua_State lua_State;

s32 lua_gettop(lua_State *);
s32 lua_next(lua_State *, s32);
void lua_pushnil(lua_State *);
void lua_settop(lua_State *, s32);
f32 lua_tonumber(lua_State *, s32);
const char *lua_tostring(lua_State *, s32);
s32 lua_type(lua_State *, s32);
s32 strcmp(const char *, const char *);

f32 script_getNumber(lua_State *arg0, s32 arg1, const char *arg2, f32 fparg0) {
    if (lua_gettop(arg0) >= arg1) {
        lua_pushnil(arg0);
loop_2:
        if (lua_next(arg0, arg1) == 0) {
            /* matching device: keep the surrounding instructions in order. */
            __asm__ volatile("" ::: "memory");
            return fparg0;
        }
        if ((lua_type(arg0, -2) == 4) && (strcmp(lua_tostring(arg0, -2), arg2) == 0)) {
            return lua_tonumber(arg0, -1);
        }
        lua_settop(arg0, -2);
        goto loop_2;
    }
    return fparg0;
}
