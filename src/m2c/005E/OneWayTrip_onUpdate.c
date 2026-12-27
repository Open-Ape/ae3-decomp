#include "common.h"

typedef struct Timer { f32 value; } Timer;
typedef struct Obj {
    u8 pad0[0x14];
    void *target;
    u8 pad18[0x28];
    Timer timer;
    s32 state;
} Obj;

s32 PathMotion_isStartAllowed(void *);
void Timer_advance(Timer *, f32);
f32 PathMotion_getLength(void *);
f32 Timer_clamp(Timer *, f32, f32);
void PathMotion_moveToTime(void *, f32);

/* Waits until the start is allowed, then moves the object along the path once and leaves it at the end. */
void OneWayTrip_onUpdate(Obj *p)
{
    switch (p->state) {
    case 0:
        if (PathMotion_isStartAllowed(p->target)) {
            p->state = 1;
        }
        break;
    case 1:
        Timer_advance(&p->timer, 1.0f);
        Timer_clamp(&p->timer, 0.0f, PathMotion_getLength(p->target));
        PathMotion_moveToTime(p->target, p->timer.value);
        break;
    }
}
