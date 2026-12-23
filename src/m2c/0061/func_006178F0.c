#include "common.h"

s32 func_00236928();
void lua_pushboolean(void *, s32);

s32 func_006178F0(s32 arg0, void *arg1) {
    lua_pushboolean(arg1, func_00236928());
    return 1;
}
