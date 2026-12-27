#ifndef GAME_SCRIPTS_SCRIPT_FUNCTION_H
#define GAME_SCRIPTS_SCRIPT_FUNCTION_H

/*
 * A function that the Lua scripts of the stages can call. Each one is an object of a class of its own: its name, and call.
 */
#include "game/scripts/lua.h"

struct ScriptFunction {
    u8 pad04[0x2C];

    ScriptFunction(const char *name);
    /* Gets the arguments from the stack of the state, puts its results there and returns how many they are. */
    virtual s32 call(lua_State *state) = 0;
    virtual ~ScriptFunction() {}
};                              /* 0x30 */

extern "C" {
/* From here on the scripts have it. */
void ScriptFunction_register(ScriptFunction *function);
}

#endif
