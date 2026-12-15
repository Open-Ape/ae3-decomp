#include "common.h"

typedef struct { u8 pad[4]; f32 f4; f32 f8; f32 fC; f32 f10; } S;
extern f32 D_00635488;

void func_001080F4(S *p) {
    if (p->f8 == 0.0f) {
        return;
    }
    p->f4 += p->f10 * D_00635488;
    p->f8 -= D_00635488;
    if (p->f8 <= 0.0f) {
        p->f8 = 0.0f;
        p->f10 = 0.0f;
        p->f4 = p->fC;
    }
}
