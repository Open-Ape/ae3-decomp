#include "common.h"

extern s32 D_00647C20[];
s32 func_00229220(void *, s32);

s32 func_00222078(void *p) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (func_00229220(p, D_00647C20[i]) == 2) {
            return 1;
        }
    }
    return 0;
}
