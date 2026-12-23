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
}

struct Name {
    u128 a, b;
};

/* A Lua table on the stack of a state. */
struct Table {
    lua_State *state;
    s32 index;
};

extern "C" Name Octaword_fromText(const char *);

/* Looks up a string key in the table; returns its text as a name, or the fallback, which is passed by value. */
extern "C" Name func_00255F6C(Table *table, const char *key, Name fallback)
{
    s32 index = table->index;
    if (lua_gettop(table->state) >= index) {
        lua_pushnil(table->state);
        while (lua_next(table->state, index)) {
            if (lua_type(table->state, -2) == 4 && strcmp(lua_tostring(table->state, -2), key) == 0)
                return Octaword_fromText(lua_tostring(table->state, -1));
            lua_settop(table->state, -2);
        }
    }
    return fallback;
}
