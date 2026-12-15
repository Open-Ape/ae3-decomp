#include "common.h"

typedef struct Timer { f32 value; } Timer;
typedef struct Obj {
    u8 pad0[0x14];
    void *target;
    u8 pad18[0x28];
    Timer timer;
    s32 state;
} Obj;

s32 func_0038003C(void *);
void func_0037A738(Timer *, f32);
f32 func_0037FE68(void *);
void func_0037A75C(Timer *, f32, f32);
void func_0037FAF0(void *, f32);

void func_005EE81C(Obj *p)
{
    switch (p->state) {
    case 0:
        if (func_0038003C(p->target)) {
            p->state = 1;
        }
        break;
    case 1:
        func_0037A738(&p->timer, 1.0f);
        func_0037A75C(&p->timer, 0.0f, func_0037FE68(p->target));
        func_0037FAF0(p->target, p->timer.value);
        break;
    }
}
