#include "common.h"

s32 func_001F6EAC(void *, s32);

s32 func_001F6F14(void *a, s32 *v) {
    s32 x = func_001F6EAC(a, v[0]);
    s32 y = func_001F6EAC(a, v[1]);
    s32 z = func_001F6EAC(a, v[2]);
    return func_001F6EAC(a, x + y + z);
}
