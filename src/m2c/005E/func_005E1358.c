#include "common.h"

typedef struct Obj {
    u8 pad0[0x178];
    f32 target;
    f32 speed;
    f32 angle;
    f32 f184;
    u8 pad188[4];
    u8 done;
} Obj;

f32 func_00377CB8(f32);
f32 func_00377AF4(f32, f32);

/* matching device: abs.s as a one-instruction asm helper (GCC schedules its own abs.s too early) */
static inline f32 AbsF(f32 x)
{
    f32 r;
    __asm__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

void func_005E1358(Obj *p, f32 angle, f32 rate)
{
    f32 a = func_00377CB8(angle);
    f32 d;
    p->angle = a;
    d = func_00377AF4(p->target, a);
    if (AbsF(d) < rate * 4.0f) {
        p->speed = 0.0f;
        p->done = 1;
    } else {
        if (0.0f < d) {
            p->speed = rate;
        } else {
            p->speed = -rate;
        }
        p->f184 = 0.0f;
        p->done = 0;
    }
}
