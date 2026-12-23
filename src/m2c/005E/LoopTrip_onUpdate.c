#include "common.h"

/* Layout inferred from the target pointer and the adjacent timer and state. */
typedef struct {
    u8 pad[0x14];
    void *target;
    u8 gap[0x28];
    f32 value;
    s32 state;
} LoopTrip;

s32 func_0038003C(void *);
f32 func_00380030(void *);
f32 func_0037FE68(void *);
void Timer_advance(f32 *, f32);
f32 Timer_get(f32 *);
void Timer_subtract(f32 *, f32);
void Timer_set(f32 *, f32);
void func_0037FAF0(void *, f32);

void LoopTrip_onUpdate(LoopTrip *p)
{
    switch (p->state) {
    case 0:
        if (func_0038003C(p->target))
            p->state = 1;
        break;
    case 1: {
        f32 *timer = &p->value;
        f32 current;
        Timer_advance(timer, func_00380030(p->target));
        current = Timer_get(timer);
        if (current > func_0037FE68(p->target)) {
            Timer_subtract(timer, func_0037FE68(p->target));
        } else if (Timer_get(timer) < 0.0f) {
            f32 adjusted;
            void *target = p->target;
            f32 sum = *timer;
            sum += func_0037FE68(target);
            Timer_set(&adjusted, sum);
            p->value = adjusted;
        }
        func_0037FAF0(p->target, p->value);
        break;
    }
    }
}
