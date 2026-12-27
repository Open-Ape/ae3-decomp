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
Timer *MonkeyMotion_construct(Timer *, void *, s128 *, f32);
void MonkeyMotion_setTime(void *, f32);
s32 MonkeyMotion_isOver(void **);

/* Starts the motion in the first frame, without its first seconds if wanted, and waits until it is over; only a wish
 * to stop at once ends it earlier. */
s32 monkey_MotionProcess_update(Action *self, s32 flags)
{
    s32 result = 1;
    s32 skip = (flags >> 1) & 1;
    if (!(u8)skip) {
        Timer *timer = &self->timer;
        if (!timer->ptr) {
            Timer tmp;
            MonkeyMotion_construct(&tmp, self->actor->model, self->name, self->duration);
            *timer = tmp;
            if (self->delay > 0) {
                MonkeyMotion_setTime(timer, self->delay);
                result = 0;
            } else {
                result = 0;
            }
        } else {
            result = MonkeyMotion_isOver(&timer->ptr) ? 2 : 0;
        }
    }
    return result;
}
