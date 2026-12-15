#include "common.h"

typedef struct {
    u8 pad0[0x30];
    void *target;
    u8 pad34[0x4];
    f32 from;
    f32 cur;
    f32 step;
    _Bool active;
} S_0025AB24;

extern f32 D_00635484;

void func_00362DA4(void *target, f32 v);

void func_0025AB24(S_0025AB24 *p, f32 v, f32 time)
{
    if (time > 0.0f) {
        p->cur = v;
        p->active = 1;
        p->step = (v - p->from) / (D_00635484 * time);
    } else {
        void *t = p->target;
        p->from = v;
        p->cur = v;
        func_00362DA4(t, v);
        p->active = 0;
    }
}
