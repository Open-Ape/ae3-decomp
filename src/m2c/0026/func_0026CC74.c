#include "common.h"

typedef struct {
    s32 state;
    u8 pad[4];
    f32 scale;
    f32 time;
} Fade;

extern Fade *D_006496F4;
extern f32 D_00635488;

void func_0026CC74(u8 instant) {
    Fade *f = D_006496F4;
    if (instant) {
        f->time = 0.0f;
        f->scale = 1.0f;
    } else {
        f->time = D_00635488 + D_00635488;
    }
    D_006496F4->state = 2;
}
