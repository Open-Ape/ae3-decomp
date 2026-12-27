#include "common.h"
#include "m2c_macros.h"

M2C_UNK luaParam_setNamespace(s32);

/* Chooses the name of an object as namespace; stage objects do this before they read their own values of lua_param. */
void luaParam_setNamespaceFromEntity(s32 arg0) {
    if (arg0 != 0) {
        luaParam_setNamespace(arg0 + 0x10);
    }
}
