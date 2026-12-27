#include "common.h"

/* The lookup supplies two 32-byte names and a scalar to the object constructor. */
struct Key {
    s128 low, high;

    Key() {}
    explicit Key(s128 value) : low(value), high(value) {}
    /* matching device: initialize the temporary and the default name from the same source. */
    Key(const Key &rhs, Key &dst) {
        const s128 &l = rhs.low, &h = rhs.high;
        low = l;
        high = h;
        dst.low = l;
        dst.high = h;
    }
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

f32 lua_tonumber(lua_State *, s32);
void lua_pushlightuserdata(lua_State *, void *);

extern const char D_006E0AB8[], D_006E2D90[], D_006E2DF0[];
extern const Key D_006E2DD0;
void *OrderSe_create(void *, void *, f32);

s32 script_c_ctrl_se(lua_State *L)
{
    Key name;
    Key other(0);
    Key(D_006E2DD0, name);
    f32 scale = 1.0f;
    if (lua_gettop(L) >= 2) {
        lua_pushnil(L);
        while (lua_next(L, 2)) {
            if (lua_type(L, -2) == 4) {
                const char *key = lua_tostring(L, -2);
                if (!strcmp(key, D_006E0AB8))
                    name = Octaword_fromText(lua_tostring(L, -1));
                else if (!strcmp(key, D_006E2D90))
                    other = Octaword_fromText(lua_tostring(L, -1));
                else if (!strcmp(key, D_006E2DF0))
                    scale = lua_tonumber(L, -1);
            }
            lua_settop(L, -2);
        }
    }
    lua_pushlightuserdata(L, OrderSe_create(&name, &other, scale));
    return 1;
}
}
