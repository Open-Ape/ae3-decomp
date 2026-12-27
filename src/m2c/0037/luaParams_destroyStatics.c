#include "common.h"
#include "m2c_macros.h"

M2C_UNK luaParams_initStatics(M2C_UNK, M2C_UNK);

/* Runs at program end and frees the storage of lua_param. */
void luaParams_destroyStatics(void) {
    luaParams_initStatics(0, 0xFFFF);
}
