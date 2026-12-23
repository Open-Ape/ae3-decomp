#include "common.h"

struct Key {
    s128 low, high;

    Key() {}
    explicit Key(s128 value) : low(value), high(value) {}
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

Key script_getName(lua_State *arg0, s32 arg1, const char *arg2, const char *fallback) {
    if (lua_gettop(arg0) >= arg1) {
        lua_pushnil(arg0);
loop_2:
        if (lua_next(arg0, arg1) == 0) {
            /* matching device: keep the surrounding instructions in order. */
            __asm__ volatile("" ::: "memory");
            return Key(0);
        }
        if ((lua_type(arg0, -2) == 4) && (strcmp(lua_tostring(arg0, -2), arg2) == 0)) {
            return Octaword_fromText(lua_tostring(arg0, -1));
        }
        lua_settop(arg0, -2);
        goto loop_2;
    }
    return Key(0);
}

}
