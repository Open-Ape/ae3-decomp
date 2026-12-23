#include "m2c_ee_packed.h"

struct lua_State;

/* Whether all four words of two quadwords are equal. */
static inline s32 equalHalf(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 inverted = ~(u64)packed;
    s32 same;
    /* matching device: test the inverted comparison flags at once. */
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(inverted));
    return same;
}

struct Name {
    /* matching device: the two halves are copied as one aggregate. */
    struct Halves { s128 a, b; } v;
    Name() {}
    Name(const Name &o) : v(o.v) {}
    Name &operator=(const Name &o) { v = o.v; return *this; }
    bool operator==(const Name &o) const { return equalHalf(v.a, o.v.a) && equalHalf(v.b, o.v.b); }
};

/* Layout inferred from the one field used here. */
struct Table {
    u8 pad0[0x28];
    u8 enabled;
};

extern "C" {
extern const Name D_006E1DA0, D_006E1DC0;
Name Octaword_fromText(const char *);
void func_003A5988(Table *, const Name *, const Name *);
s32 lua_gettop(lua_State *);
s32 lua_next(lua_State *, s32);
void lua_pushnil(lua_State *);
void lua_settop(lua_State *, s32);
const char *lua_tostring(lua_State *, s32);
s32 lua_type(lua_State *, s32);
s32 lua_toboolean(lua_State *, s32);
}

/* Reads a script table: one key holds a list of name pairs, the other a switch. */
extern "C" void func_00213B34(lua_State *state, Table *self)
{
    lua_pushnil(state);
    while (lua_next(state, 2)) {
        if (lua_type(state, -2) == 4) {
            Name key = Octaword_fromText(lua_tostring(state, -2));
            if (key == Name(D_006E1DA0)) {
                s32 list = lua_gettop(state);
                lua_pushnil(state);
                while (lua_next(state, list)) {
                    s32 pair = lua_gettop(state);
                    Name first, second;
                    lua_pushnil(state);
                    if (lua_next(state, pair)) {
                        if (lua_type(state, -1) == 4)
                            first = Octaword_fromText(lua_tostring(state, -1));
                        lua_settop(state, -2);
                        if (lua_next(state, pair)) {
                            if (lua_type(state, -1) == 4) {
                                second = Octaword_fromText(lua_tostring(state, -1));
                                func_003A5988(self, &first, &second);
                            }
                            lua_settop(state, -2);
                        }
                    }
                    while (lua_next(state, pair))
                        lua_settop(state, -2);
                    lua_settop(state, -2);
                }
            } else if (key == Name(D_006E1DC0)) {
                if (lua_toboolean(state, -1))
                    self->enabled = 1;
            }
        }
        lua_settop(state, -2);
    }
}
