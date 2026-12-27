#ifndef GAME_SYSTEM_LUA_SCRIPT_H
#define GAME_SYSTEM_LUA_SCRIPT_H

#include "game/types.h"

struct lua_State;

/*
 * One Lua state (Lua 5.0) with nothing in it: no library and no function of the game; the owner enters those that its script needs.
 * There are two owners: area_runSetupScripts runs the scripts in the folder of a stage and calls their function setupArea, and the player of
 * scenes runs the script of a scene (demo_init, demo_end). The names of the class and of its methods are not original.
 */
class LuaScript {
public:
    LuaScript();
    ~LuaScript();

    /* Runs a script from memory. Returns the error message, 0 if all went well. `name` is for these messages; it can be 0. If Lua
     * cannot read the script, the message is only that a text cannot be called. */
    const char *doBuffer(const char *data, unsigned int size, const char *name);
    /* Calls a function of the script without arguments. Errors are lost. */
    void call(const char *function);
    /* Calls a function of the script with a table {key = value}. `pairs` holds a key and its value, then 0. Errors are lost. */
    void callWithTable(const char *function, const char **pairs);
    /* The value of a global variable as a name; an empty one if there is no such variable. */
    simd::Octaword getName(const char *variable);
    /* Sets a global variable. Nothing calls it. */
    void setString(const char *variable, const char *value);

    /* Calls the function on the stack; returns the error message, 0 if all went well. */
    static const char *pcall(lua_State *state, int arguments, int results);

    lua_State *state;           /* 0x00 */
};

/* sizeof is 4. */

#endif
