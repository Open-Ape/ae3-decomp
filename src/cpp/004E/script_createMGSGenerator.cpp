#include "common.h"

struct lua_State;
struct Name;
extern "C" {
const char *lua_tostring(lua_State *, s32);
void lua_pushnil(lua_State *);
s32 lua_next(lua_State *, s32);
void lua_settop(lua_State *, s32);
void Octaword_fromText(Name *, const char *);
void MGSGeneratorEntity_create(Name *, Name *, s32);
}

struct Name {
    u128 lo, hi;
    Name() {}
    Name(const char *text) { Octaword_fromText(this, text); }
};

/* The stack layout holds a key followed by ten names supplied by the Lua table. */
extern "C" s32 script_createMGSGenerator(void *self, lua_State *L) {
    Name key(lua_tostring(L, 1));
    Name entries[10];
    s32 count = 0;

    lua_pushnil(L);
    while (lua_next(L, 2)) {
        entries[count++] = Name(lua_tostring(L, -1));
        lua_settop(L, -2);
    }
    MGSGeneratorEntity_create(&key, entries, count);
    return 0;
}
