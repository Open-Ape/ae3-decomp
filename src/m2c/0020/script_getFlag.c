#include "common.h"

typedef struct lua_State Lua;
int lua_gettop(Lua *);
void lua_pushnil(Lua *);
int lua_next(Lua *, int);
int lua_type(Lua *, int);
const char *lua_tostring(Lua *, int);
int strcmp(const char *, const char *);
int lua_toboolean(Lua *, int);
void lua_settop(Lua *, int);

_Bool script_getFlag(Lua *state, int index, const char *key, _Bool fallback)
{
    _Bool def = fallback;
    _Bool out = def;
    if (lua_gettop(state) >= index) {
        lua_pushnil(state);
loop:
        if (!lua_next(state, index)) {
            /* matching device: keep the fallback separate from the boolean return. */
            __asm__ volatile("" ::: "memory");
            out = def;
        } else if (lua_type(state, -2) == 4 && strcmp(lua_tostring(state, -2), key) == 0) {
            return lua_toboolean(state, -1) != 0;
        } else {
            lua_settop(state, -2);
            goto loop;
        }
    }
    return out;
}
