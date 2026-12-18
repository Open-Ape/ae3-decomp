#include "common.h"

/* Layout inferred from the target pointer and the adjacent timer and state. */
typedef struct {
    u8 pad[0x14];
    void *target;
    u8 gap[0x28];
    f32 value;
    s32 state;
} Object;

s32 func_0038003C(void *);
f32 func_00380030(void *);
f32 func_0037FE68(void *);
void func_0037A738(f32 *, f32);
f32 func_0037A6E4(f32 *);
void func_0037A6EC(f32 *, f32);
void func_0037A6DC(f32 *, f32);
void func_0037FAF0(void *, f32);

void func_005EE71C(Object *p)
{
    switch (p->state) {
    case 0:
        if (func_0038003C(p->target))
            p->state = 1;
        break;
    case 1: {
        f32 *timer = &p->value;
        f32 current;
        func_0037A738(timer, func_00380030(p->target));
        current = func_0037A6E4(timer);
        if (current > func_0037FE68(p->target)) {
            func_0037A6EC(timer, func_0037FE68(p->target));
        } else if (func_0037A6E4(timer) < 0.0f) {
            f32 adjusted;
            void *target = p->target;
            f32 sum = *timer;
            sum += func_0037FE68(target);
            func_0037A6DC(&adjusted, sum);
            p->value = adjusted;
        }
        func_0037FAF0(p->target, p->value);
        break;
    }
    }
}
