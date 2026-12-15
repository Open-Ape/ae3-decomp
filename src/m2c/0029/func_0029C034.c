#include "common.h"

extern s16 D_006F26C8[];

s32 func_0029C034(s32 id) {
    s32 i;
    for (i = 0; D_006F26C8[i] != 0; i++) {
        if (id == D_006F26C8[i]) {
            return 0;
        }
    }
    return 1;
}
