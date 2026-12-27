#include "common.h"

/* Layout inferred from the target pointer and the adjacent timer and state. */
typedef struct {
    u8 pad[0x14];
    void *target;
    u8 gap[0x28];
    f32 value;
    s32 state;
} LoopTrip;

s32 PathMotion_isStartAllowed(void *);
f32 PathMotion_getSpeed(void *);
f32 PathMotion_getLength(void *);
void Timer_advance(f32 *, f32);
f32 Timer_get(f32 *);
void Timer_subtract(f32 *, f32);
void Timer_set(f32 *, f32);
void PathMotion_moveToTime(void *, f32);

void LoopTrip_onUpdate(LoopTrip *p)
{
    switch (p->state) {
    case 0:
        if (PathMotion_isStartAllowed(p->target))
            p->state = 1;
        break;
    case 1: {
        f32 *timer = &p->value;
        f32 current;
        Timer_advance(timer, PathMotion_getSpeed(p->target));
        current = Timer_get(timer);
        if (current > PathMotion_getLength(p->target)) {
            Timer_subtract(timer, PathMotion_getLength(p->target));
        } else if (Timer_get(timer) < 0.0f) {
            f32 adjusted;
            void *target = p->target;
            f32 sum = *timer;
            sum += PathMotion_getLength(target);
            Timer_set(&adjusted, sum);
            p->value = adjusted;
        }
        PathMotion_moveToTime(p->target, p->value);
        break;
    }
    }
}
