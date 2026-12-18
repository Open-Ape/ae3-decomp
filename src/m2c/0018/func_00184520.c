#include "common.h"

typedef struct {
    f32 angle, value, b, c, d;
    u8 flag, active;
} Wave;

typedef struct {
    f32 a, b;
    u8 active;
} Range;

typedef struct State State;
typedef struct Receiver Receiver;
typedef struct {
    void (*enter)(Receiver *, State *);
    void (*leave)(Receiver *, State *);
} Callbacks;

struct Receiver {
    Callbacks *callbacks;
};

struct State {
    f32 angle, b, c, range;
    u8 enabled;
    f32 delay, remaining;
    u8 first, second;
    Receiver *receiver;
    u8 active;
};

void func_00235B20(Wave *, s32, f32, f32, f32, f32);
s32 func_00235D04(Wave *, s128, s128, s128, u8, u8);
void func_00236024(Range *, f32, f32);
s32 func_00236114(Range *, s128, s128, s128, u8, u8);
extern f32 D_00635488;

void func_00184520(State *s, const s128 *a, const s128 *b, const s128 *c)
{
    Wave wave;
    Range range;
    Receiver *receiver;
    u8 first, second;
    u8 active = 0;

    func_00235B20(&wave, 0, s->angle, s->b, s->c, 0.0f);
    wave.active = s->enabled;
    func_00236024(&range, s->range, s->c);
    first = s->first;
    second = s->second;
    range.active = 0;
    if (func_00235D04(&wave, *a, *b, *c, first, second) ||
        func_00236114(&range, *a, *b, *c, s->first, s->second))
        active = 1;

    if (active) {
        s->remaining -= D_00635488;
        if (s->remaining > 0.0f)
            active = 0;
    } else {
        s->remaining = s->delay;
    }

    receiver = s->receiver;
    if (receiver) {
        if (s->active) {
            if (!active)
                receiver->callbacks->leave(receiver, s);
        } else if (active == 1) {
            receiver->callbacks->enter(receiver, s);
        }
    }
    s->active = active;
}
