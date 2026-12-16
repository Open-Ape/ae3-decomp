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

f32 func_00256070(void *arg0, const char *arg1, f32 fparg0) {
    s32 temp_s1;

    temp_s1 = M2C_FIELD(arg0, s32 *, 4);
    if (lua_gettop(M2C_FIELD(arg0, lua_State **, 0)) >= temp_s1) {
        lua_pushnil(M2C_FIELD(arg0, lua_State **, 0));
loop_2:
        if (lua_next(M2C_FIELD(arg0, lua_State **, 0), temp_s1) == 0) {
            /* matching device: keep the surrounding instructions in order. */
            __asm__ volatile("" ::: "memory");
            return fparg0;
        }
        if (lua_type(M2C_FIELD(arg0, lua_State **, 0), -2) == 4) {
            if (strcmp(lua_tostring(M2C_FIELD(arg0, lua_State **, 0), -2), arg1) == 0) {
                return lua_tonumber(M2C_FIELD(arg0, lua_State **, 0), -1);
            }
        }
        lua_settop(M2C_FIELD(arg0, lua_State **, 0), -2);
        goto loop_2;
    }
    return fparg0;
}
