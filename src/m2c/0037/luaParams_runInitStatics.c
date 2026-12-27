#include "common.h"
#include "m2c_macros.h"

M2C_UNK luaParams_initStatics(M2C_UNK, M2C_UNK);

/* Runs at program start and creates the storage of lua_param. */
void luaParams_runInitStatics(void) {
    luaParams_initStatics(1, 0xFFFF);
}
