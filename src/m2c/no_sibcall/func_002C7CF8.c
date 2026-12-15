#include "common.h"

typedef struct { u8 pad[0x244]; f32 f244; u8 pad2[0x28]; f32 f270; s32 h274; s32 h278; u8 pad3[0x10]; s32 h28C; } S;
extern f32 D_00635488;
s32 func_002C7B74(S *);
s32 func_002CA3A8(s32, s32, s32);
s32 func_002C7BE8(S *);

s32 func_002C7CF8(S *p) {
    if (func_002C7B74(p)) {
        return 1;
    }
    p->f244 -= D_00635488 * p->f270;
    if (p->f244 > 0.0f) {
        return 0;
    }
    p->h28C = func_002CA3A8(p->h278, p->h274, p->h28C);
    return func_002C7BE8(p);
}
