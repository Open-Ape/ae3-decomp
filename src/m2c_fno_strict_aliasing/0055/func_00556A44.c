#include "common.h"

/* matching device: -fno-strict-aliasing keeps the timer copy before the delay load. */

typedef struct { void *ptr; s32 fields[9]; } Timer;
typedef struct { u8 pad[0x14]; void *model; } Actor;
typedef struct {
    void *vt;
    Actor *actor;
    u8 gap[8];
    s128 name[2];
    f32 duration, delay;
    Timer timer;
} Action;
Timer *func_003138C4(Timer *, void *, s128 *, f32);
void func_00313A74(void *, f32);
s32 func_00313A88(void **);

s32 func_00556A44(Action *self, s32 flags)
{
    s32 result = 1;
    s32 skip = (flags >> 1) & 1;
    if (!(u8)skip) {
        Timer *timer = &self->timer;
        if (!timer->ptr) {
            Timer tmp;
            func_003138C4(&tmp, self->actor->model, self->name, self->duration);
            *timer = tmp;
            if (self->delay > 0) {
                func_00313A74(timer, self->delay);
                result = 0;
            } else {
                result = 0;
            }
        } else {
            result = func_00313A88(&timer->ptr) ? 2 : 0;
        }
    }
    return result;
}
