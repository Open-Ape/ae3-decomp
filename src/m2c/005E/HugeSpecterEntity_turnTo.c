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

f32 hugeSpecter_wrapAngle(f32);
f32 hugeSpecter_angleDifference(f32, f32);

/* matching device: abs.s as a one-instruction asm helper (GCC schedules its own abs.s too early) */
static inline f32 AbsF(f32 x)
{
    f32 r;
    __asm__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Starts the turn to an angle in radians with the given speed for each frame; counts as finished at once if the angle
 * is almost reached. */
void HugeSpecterEntity_turnTo(Obj *p, f32 angle, f32 rate)
{
    f32 a = hugeSpecter_wrapAngle(angle);
    f32 d;
    p->angle = a;
    d = hugeSpecter_angleDifference(p->target, a);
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
