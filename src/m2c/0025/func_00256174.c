#include "common.h"

typedef struct lua_State lua_State;
typedef struct {
    lua_State *state;
    s32 index;
} Table;

s32 lua_gettop(lua_State *);
s32 lua_next(lua_State *, s32);
void lua_pushnil(lua_State *);
void lua_settop(lua_State *, s32);
s32 lua_toboolean(lua_State *, s32);
const char *lua_tostring(lua_State *, s32);
s32 lua_type(lua_State *, s32);
s32 strcmp(const char *, const char *);

s32 func_00256174(Table *table, const char *key, s32 fallback)
{
    s32 index = table->index;
    s32 value = fallback & 0xFF;
    if (lua_gettop(table->state) >= index) {
        lua_pushnil(table->state);
        while (lua_next(table->state, index)) {
            if (lua_type(table->state, -2) == 4 &&
                strcmp(lua_tostring(table->state, -2), key) == 0) {
                return lua_toboolean(table->state, -1) != 0;
            }
            lua_settop(table->state, -2);
        }
        /* matching device: keep the fallback in s2 until the end of the traversal. */
        register s32 saved asm("s2") = value;
        asm("" : "+r"(saved));
        value = saved;
    }
    return value;
}
