#ifndef GAME_SCRIPTS_LUA_H
#define GAME_SCRIPTS_LUA_H

/*
 * The part of Lua 5.0 that the script functions of the game use. The library itself is in src/lib/lua-5.0, built with numbers
 * of 32 bits (f32).
 *
 * A script function gets its arguments on the stack of the Lua state: lua_tostring(state, 1) is the first one. It pushes its
 * results and returns how many there are.
 */

#include "common.h"

struct lua_State;

typedef s32 (*lua_CFunction)(lua_State *state);

/* In place of an index of the stack: the table of the global variables. */
#define LUA_GLOBALSINDEX (-10001)

/* lua_type */
#define LUA_TBOOLEAN 1

extern "C" {
/* Which type a value has: LUA_TBOOLEAN, ...; -1 if there is no such argument. */
s32 lua_type(lua_State *state, s32 index);
s32 lua_gettop(lua_State *state);
void lua_settop(lua_State *state, s32 index);
f32 lua_tonumber(lua_State *state, s32 index);
s32 lua_toboolean(lua_State *state, s32 index);
const char *lua_tostring(lua_State *state, s32 index);
void lua_pushnil(lua_State *state);
void lua_pushnumber(lua_State *state, f32 value);
void lua_pushstring(lua_State *state, const char *text);
void lua_pushcclosure(lua_State *state, lua_CFunction function, s32 upvalues);
void lua_pushboolean(lua_State *state, s32 value);
void lua_settable(lua_State *state, s32 index);
s32 lua_next(lua_State *state, s32 index);
}

#endif
