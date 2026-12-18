#include "common.h"

extern "C" f32 func_0044BD5C(u128, s32);
extern "C" u128 func_0044BD80(u128, s32, f32);

struct Component {
    /* matching device: keep the destination fixed across the lane update. */
    u128 *const value;
    s32 axis;

    Component(u128 *v, s32 index) : value(v), axis(index) {}
    Component &operator=(f32 x) {
        u128 *dst = value;
        *dst = func_0044BD80(*dst, axis, x);
        return *this;
    }
    Component &operator=(const Component &rhs) {
        return *this = func_0044BD5C(*rhs.value, rhs.axis);
    }
};

struct State {
    u8 pad[0x10];
    f32 duration;
    u128 current, target;
};

extern "C" void func_0038C44C(State *s, f32 x, f32 y, f32 duration) {
    s->duration = duration;
    if (duration == 0.0f) {
        Component currentX(&s->current, 0);
        Component targetX(&s->target, 0);
        currentX = targetX = x;
        Component currentY(&s->current, 1);
        Component targetY(&s->target, 1);
        currentY = targetY = y;
        Component currentZ(&s->current, 2);
        Component targetZ(&s->target, 2);
        currentZ = targetZ = 0.0f;
    } else {
        Component targetX(&s->target, 0);
        targetX = x;
        Component targetY(&s->target, 1);
        targetY = y;
        Component targetZ(&s->target, 2);
        targetZ = 0.0f;
    }
}
