// Looks up a string field by name in the Lua table at `index` and returns it as a key, or `fallback` when the table
// has no such field.
#include "common.h"

/* No copy constructor is declared: returning `fallback` then copies it as plain data. */
struct Key {
    s128 low, high;

    Key() : low(0), high(0) {}
};

typedef struct lua_State lua_State;

enum { LUA_TSTRING = 4 };

extern "C" {
Key Octaword_fromText(const char *);
s32 lua_gettop(lua_State *);
s32 lua_next(lua_State *, s32);
void lua_pushnil(lua_State *);
void lua_settop(lua_State *, s32);
const char *lua_tostring(lua_State *, s32);
s32 lua_type(lua_State *, s32);
s32 strcmp(const char *, const char *);

Key script_getNameOr(lua_State *state, s32 index, const char *name, Key fallback)
{
    if (lua_gettop(state) >= index) {
        lua_pushnil(state);
        while (lua_next(state, index)) {
            if (lua_type(state, -2) == LUA_TSTRING && strcmp(lua_tostring(state, -2), name) == 0)
                return Octaword_fromText(lua_tostring(state, -1));
            lua_settop(state, -2);
        }
    }
    return fallback;
}
}
