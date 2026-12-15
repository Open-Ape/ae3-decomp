#include "common.h"

s32 func_00105A28(void *, s32);

void func_00105AC4(s32 *out, void *a, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        out[i] = func_00105A28(a, i);
    }
}
