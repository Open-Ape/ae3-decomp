#include "common.h"

s32 func_00385404(void *);                       /* extern */
void *func_003E5C70(void *, s32);         /* extern */
void lua_pushboolean(void *, s32);            /* extern */

s32 func_00617618(s32 arg0, void *arg1) {
    lua_pushboolean(arg1, func_00385404(func_003E5C70(arg1, 1)));
    return 1;
}
