#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"

struct lua_State;
struct Precipitation;

/* A name of up to 32 characters, compared as two quadwords. */
struct Name {
    s128 low, high;
    Name() {}
    Name(const Name &other) { *this = other; }
    bool operator==(const Name &other) const { return sameName(low, other.low) && sameName(high, other.high); }
};

extern "C" {
extern const Name D_006E2A30, D_006E2A50, D_006E2A70, D_006E2A90, D_006E2AB0;
extern const char D_006E2AD0[];
Name Octaword_fromText(const char *);
s128 quadword_fromText(const char *);
void *getSceneManager(void);
Precipitation *SceneManager_getFirst(void *);
void Scene_setEffect(Precipitation *, s32);
void Scene_setEffectParameter(Precipitation *, s128, s128);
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
    Precipitation *weather = SceneManager_getFirst(getSceneManager());
    if (name == Name(D_006E2A30))
        Scene_setEffect(weather, 0);
    else if (name == Name(D_006E2A50))
        Scene_setEffect(weather, 1);
    else if (name == Name(D_006E2A70))
        Scene_setEffect(weather, 4);
    else if (name == Name(D_006E2A90))
        Scene_setEffect(weather, 3);
    else if (name == Name(D_006E2AB0))
        Scene_setEffect(weather, 2);

    s32 top = lua_gettop(L);
    if (top >= 2) {
        lua_pushnil(L);
        while (lua_next(L, top)) {
            s128 key = quadword_fromText(lua_tostring(L, -2));
            f32 x = 0.0f, y = 0.0f, z = 0.0f;
            sscanf(lua_tostring(L, -1), D_006E2AD0, &x, &y, &z);
            Scene_setEffectParameter(weather, key, packPoint(x, y, z, 0.0f));
            lua_settop(L, -2);
        }
    }
    return 0;
}
