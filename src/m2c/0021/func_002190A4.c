#include "common.h"

void *func_0037345C(void);                                /* extern */
void lua_pushlightuserdata(void *, void *);            /* extern */

s32 func_002190A4(void *arg0) {
    lua_pushlightuserdata(arg0, func_0037345C());
    return 1;
}
