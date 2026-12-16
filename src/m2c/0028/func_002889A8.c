#include "common.h"

typedef struct {
    u8 pad[0x10];
    f32 x, y, w, f1C, f20, h, dx, dy;
    u8 pad2[0x30];
    s16 h60, h62;
} S;
extern s32 D_00649DC4;

void func_002889A8(S *p, f32 ax, f32 ay, f32 bx, f32 by) {
    f32 zero = 0.0f;
    p->f1C = zero;
    p->f20 = zero;
    bx -= ax;
    by -= ay;
    p->x = ax;
    p->y = ay;
    p->dx = bx;
    p->dy = by;
    p->w = bx;
    p->h = by;
    p->h60 = bx * 512.0f;
    p->h62 = D_00649DC4 * by;
}
