// LuaScript: a Lua state that runs the game's scripts (class and member names are guesses; the class has one
// member, the lua_State). This file has doBuffer (0x0036CD84), getName (0x0036CEEC) and setString (0x0036CF88).
#include "common.h"

typedef struct lua_State lua_State;
typedef const char *(*lua_Chunkreader)(lua_State *L, void *ud, unsigned int *size);
#define LUA_GLOBALSINDEX (-10001)
#define LUA_MULTRET (-1)
#define LUA_TNIL 0

extern "C" {
int lua_load(lua_State *L, lua_Chunkreader reader, void *data, const char *chunkname);
void lua_pushstring(lua_State *L, const char *s);
void lua_gettable(lua_State *L, int idx);
void lua_settable(lua_State *L, int idx);
int lua_type(lua_State *L, int idx);
const char *func_003E5C70(lua_State *L, int idx); // lua_tostring (Lua 5.0, lapi.c)
void func_003E5730(lua_State *L, int idx);        // lua_settop
// lua_load's reader for a buffer in memory (an inline function emitted elsewhere)
const char *func_005B9950(lua_State *L, void *buffer, unsigned int *size);
}
extern const char D_00715618[]; // ""

// A name of up to 32 characters in two quadwords (the class is called Name elsewhere in src/cpp).
struct Name {
    Name()
    {
        a = 0;
        b = 0;
    }
    Name(const char *s);
    u128 a, b;
};

struct LuaBuffer {
    const char *data;
    unsigned int size;
};

class LuaScript {
public:
    const char *doBuffer(const char *data, unsigned int size, const char *name);
    Name getName(const char *variable);
    void setString(const char *variable, const char *value);

    // lua_pcall; returns the error message, or NULL (0x0036CCC0)
    static const char *pcall(lua_State *L, int nargs, int nresults);

    lua_State *m_L;
};

const char *LuaScript::doBuffer(const char *data, unsigned int size, const char *name)
{
    LuaBuffer buffer;
    buffer.data = data;
    buffer.size = size;
    lua_load(m_L, func_005B9950, &buffer, name != NULL ? name : D_00715618);
    return pcall(m_L, 0, LUA_MULTRET);
}

Name LuaScript::getName(const char *variable)
{
    lua_pushstring(m_L, variable);
    lua_gettable(m_L, LUA_GLOBALSINDEX);
    if (lua_type(m_L, 1) == LUA_TNIL) {
        return Name();
    }
    Name name(func_003E5C70(m_L, 1));
    func_003E5730(m_L, -2);
    return name;
}

void LuaScript::setString(const char *variable, const char *value)
{
    lua_pushstring(m_L, variable);
    lua_pushstring(m_L, value);
    lua_settable(m_L, LUA_GLOBALSINDEX);
}
