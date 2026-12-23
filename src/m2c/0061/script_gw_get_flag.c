#include "common.h"

s32 func_00385404(void *);
void *func_003E5C70(void *, s32);
void lua_pushboolean(void *, s32);

s32 script_gw_get_flag(s32 arg0, void *arg1) {
    lua_pushboolean(arg1, func_00385404(func_003E5C70(arg1, 1)));
    return 1;
}
