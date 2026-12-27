#include "common.h"

/* The key copy uses two consecutive quadwords. */
struct Key {
    s128 low, high;

    Key() {}
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
};

extern "C" {
Key Octaword_fromText(const char *);

typedef struct lua_State lua_State;

s32 lua_gettop(lua_State *);
s32 lua_next(lua_State *, s32);
void lua_pushnil(lua_State *);
void lua_settop(lua_State *, s32);
const char *lua_tostring(lua_State *, s32);
s32 lua_type(lua_State *, s32);
s32 strcmp(const char *, const char *);
void lua_pushlightuserdata(lua_State *, void *);

extern const char D_006E0AB8[];
extern const Key D_006E2DB0;
void *OrderSeStop_create(const Key &);

s32 script_c_ctrl_se_stop(lua_State *L)
{
    Key name;
    name = Key(D_006E2DB0);
    if (lua_gettop(L) >= 2) {
        lua_pushnil(L);
        while (lua_next(L, 2)) {
            if (lua_type(L, -2) == 4 && !strcmp(lua_tostring(L, -2), D_006E0AB8))
                name = Octaword_fromText(lua_tostring(L, -1));
            lua_settop(L, -2);
        }
    }
    lua_pushlightuserdata(L, OrderSeStop_create(name));
    return 1;
}
}
