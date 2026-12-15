#include "common.h"

typedef struct { u8 pad[8]; s16 x; s16 y; } S;
s32 func_003197E4(S *, s32 *, s32 *);

s32 func_00319C80(S *p, s32 *x, s32 *y) {
    if (!func_003197E4(p, x, y)) {
        return 0;
    }
    *x = p->x;
    *y = p->y;
    return 1;
}
