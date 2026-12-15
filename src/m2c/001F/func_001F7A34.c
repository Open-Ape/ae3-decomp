#include "common.h"

typedef struct { u8 pad[4]; s32 h4; } S;
extern s32 D_00646A08[];
s32 func_001F796C(S *);

s32 func_001F7A34(S *p) {
    s32 r = D_00646A08[p->h4 - 1];
    if (func_001F796C(p) != 0 && p->h4 == 2) {
        r++;
    }
    return r;
}
