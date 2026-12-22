#include "common.h"

s32 func_00236928();                                /* extern */
void lua_pushboolean(void *, s32);            /* extern */

s32 func_006178F0(s32 arg0, void *arg1) {
    lua_pushboolean(arg1, func_00236928());
    return 1;
}
