#include "common.h"
#include "m2c_ee_packed.h"

struct lua_State;
struct Precipitation;

static inline s32 equalHalf(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 bits = packed;
    s32 same;
    /* matching device: test the inverted comparison flags at once. */
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(~bits));
    return same;
}

/* A name of up to 32 characters, compared as two quadwords. */
struct Name {
    s128 low, high;
    Name() {}
    Name(const Name &other) { *this = other; }
    bool operator==(const Name &other) const { return equalHalf(low, other.low) && equalHalf(high, other.high); }
};

extern "C" {
extern const Name D_006E2A30, D_006E2A50, D_006E2A70, D_006E2A90, D_006E2AB0;
extern const char D_006E2AD0[];
Name Octaword_fromText(const char *);
s128 func_0035A17C(const char *);
void *func_00281870(void);
Precipitation *func_00281994(void *);
void func_002812E0(Precipitation *, s32);
void func_00281440(Precipitation *, s128, s128);
s32 lua_gettop(lua_State *);
s32 lua_next(lua_State *, s32);
void lua_pushnil(lua_State *);
void lua_settop(lua_State *, s32);
const char *lua_tostring(lua_State *, s32);
s32 sscanf(const char *, const char *, ...);
s32 script_set_scene_eff(lua_State *);
}

static inline s128 packPoint(f32 x, f32 y, f32 z, f32 w)
{
    return m2c_ee_ppacw(m2c_ee_ppacw_bits(w, z), m2c_ee_ppacw_bits(y, x));
}

/* Selects the weather by name and passes it the "x y z" settings of the table in argument 2. */
s32 script_set_scene_eff(lua_State *L)
{
    Name name = Octaword_fromText(lua_tostring(L, 1));
    Precipitation *weather = func_00281994(func_00281870());
    if (name == Name(D_006E2A30))
        func_002812E0(weather, 0);
    else if (name == Name(D_006E2A50))
        func_002812E0(weather, 1);
    else if (name == Name(D_006E2A70))
        func_002812E0(weather, 4);
    else if (name == Name(D_006E2A90))
        func_002812E0(weather, 3);
    else if (name == Name(D_006E2AB0))
        func_002812E0(weather, 2);

    s32 top = lua_gettop(L);
    if (top >= 2) {
        lua_pushnil(L);
        while (lua_next(L, top)) {
            s128 key = func_0035A17C(lua_tostring(L, -2));
            f32 x = 0.0f, y = 0.0f, z = 0.0f;
            sscanf(lua_tostring(L, -1), D_006E2AD0, &x, &y, &z);
            func_00281440(weather, key, packPoint(x, y, z, 0.0f));
            lua_settop(L, -2);
        }
    }
    return 0;
}
