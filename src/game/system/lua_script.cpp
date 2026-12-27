/*
 * A Lua state that runs scripts of the game (see the header). Index 1 is the lowest place of the stack of Lua, -1 the highest one.
 */
#include "game/system/lua_script.h"

typedef const char *(*lua_Chunkreader)(lua_State *state, void *data, unsigned int *size);
#define LUA_GLOBALSINDEX (-10001)
#define LUA_MULTRET (-1)
#define LUA_TNIL 0

/* A script in memory that Lua has not read yet. */
struct LuaBuffer {
    const char *data;
    unsigned int size;
};

extern "C" {
lua_State *lua_open();
void lua_close(lua_State *state);
int lua_load(lua_State *state, lua_Chunkreader reader, void *data, const char *name);
int lua_pcall(lua_State *state, int arguments, int results, int errorFunction);
void lua_pushstring(lua_State *state, const char *text);
void lua_newtable(lua_State *state);
void lua_gettable(lua_State *state, int index);
void lua_settable(lua_State *state, int index);
void lua_settop(lua_State *state, int index);
int lua_type(lua_State *state, int index);
const char *lua_tostring(lua_State *state, int index);

const char *LuaScript_readBuffer(lua_State *state, void *data, unsigned int *size);
simd::Octaword Octaword_fromText(const char *text);
}

static inline simd::Octaword emptyName()
{
    simd::Octaword name;
    name.lo = 0;
    name.hi = 0;
    return name;
}

const char *LuaScript::pcall(lua_State *state, int arguments, int results)
{
    if (lua_pcall(state, arguments, results, 0) != 0)
        return lua_tostring(state, 1);
    return 0;
}

LuaScript::LuaScript()
{
    state = lua_open();
}

LuaScript::~LuaScript()
{
    lua_close(state);
}

/* The result of lua_load is not tested. After an error in the script its message lies on the stack in place of the function; pcall then
 * tries to call this text. */
const char *LuaScript::doBuffer(const char *data, unsigned int size, const char *name)
{
    LuaBuffer buffer;
    buffer.data = data;
    buffer.size = size;
    lua_load(state, LuaScript_readBuffer, &buffer, name != 0 ? name : "");
    return pcall(state, 0, LUA_MULTRET);
}

void LuaScript::call(const char *function)
{
    lua_pushstring(state, function);
    lua_gettable(state, LUA_GLOBALSINDEX);
    pcall(state, 0, 0);
}

/* The number of arguments is the number of pairs, although the function gets one table: so it works for exactly one pair. */
void LuaScript::callWithTable(const char *function, const char **pairs)
{
    s32 i = 0;
    lua_pushstring(state, function);
    lua_gettable(state, LUA_GLOBALSINDEX);
    lua_newtable(state);
    while (pairs[i]) {
        lua_pushstring(state, pairs[i++]);
        lua_pushstring(state, pairs[i++]);
        lua_settable(state, 2);
    }
    pcall(state, i / 2, 0);
}

/* Expects an empty stack. If there is no such variable, the nil stays on the stack, and all later calls find it: they return an empty
 * name, too. */
simd::Octaword LuaScript::getName(const char *variable)
{
    lua_pushstring(state, variable);
    lua_gettable(state, LUA_GLOBALSINDEX);
    if (lua_type(state, 1) == LUA_TNIL) {
        return emptyName();
    }
    simd::Octaword name = Octaword_fromText(lua_tostring(state, 1));
    lua_settop(state, -2);
    return name;
}

void LuaScript::setString(const char *variable, const char *value)
{
    lua_pushstring(state, variable);
    lua_pushstring(state, value);
    lua_settable(state, LUA_GLOBALSINDEX);
}

/* Lua asks for the script piece by piece; it gets all of it the first time and nothing the second time. */
extern "C" const char *LuaScript_readBuffer(lua_State *, void *data, unsigned int *size)
{
    LuaBuffer *buffer = (LuaBuffer *)data;
    *size = buffer->size;
    const char *text = buffer->data;
    buffer->data = 0;
    buffer->size = 0;
    return text;
}
