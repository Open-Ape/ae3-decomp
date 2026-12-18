#include "common.h"

/* Counter and timing fields are inferred from the per-frame updates. */
typedef struct {
    u8 pad[6];
    u16 target;
} Counter;

typedef struct {
    u8 pad[4];
    u8 active, increasing;
    f32 duration;
    f32 unknown;
    f32 values[6];
    f32 scale[4];
    f32 time, frame, limit;
    s32 value;
} State;

extern Counter *func_0029157C(void);

/* matching device: -fforce-addr retains the indexed scale addresses. */
void func_002AC3B0(State *s)
{
    Counter *counter = func_0029157C();
    s32 i;

    if (s->time <= 240.0f) {
        if (s->value < counter->target) {
            ++s->value;
            s->increasing = 1;
        } else if (s->value > counter->target) {
            --s->value;
            s->increasing = 0;
        }
        s->time += 1.0f;
    } else if (s->active) {
        s->frame += 1.0f;
        if (s->duration - 1.0f <= s->frame) {
            for (i = 0; i < 6; ++i)
                s->values[i] = -(i * 0.04f);
            s->limit = 0.0f;
            s->frame = s->duration - 1.0f;
        }
    } else if (s->frame <= 0.0f) {
        s->frame = 0.0f;
        s->time = 0.0f;
        if (s->increasing) {
            if (s->value < counter->target)
                ++s->value;
            else {
                s->value = counter->target;
                s->active = 1;
            }
        } else if (s->value > counter->target) {
            --s->value;
        } else {
            s->value = counter->target;
            s->active = 1;
        }
    } else {
        s->frame -= 1.0f;
    }

    u8 ready = s->active ^ 1;
    if (s->time <= 240.0f || ready) {
        for (i = 0; i < 6; ++i) {
            s->values[i] += 0.01f;
            if (s->limit <= s->values[i])
                s->values[i] = s->limit;
        }
    }

    for (i = 0; i < 4; ++i) {
        s->scale[i] *= 0.64f;
        if (s->scale[i] <= 0.0f)
            s->scale[i] = 0.0f;
    }
}
