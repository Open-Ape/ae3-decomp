#include "common.h"

s32 func_00236928();
void lua_pushboolean(void *, s32);

s32 script_is_survival_mode(s32 arg0, void *arg1) {
    lua_pushboolean(arg1, func_00236928());
    return 1;
}
