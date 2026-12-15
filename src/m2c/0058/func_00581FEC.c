#include "common.h"

f32 func_003318A0(void *, f32);
f32 func_00331948(void *);

typedef struct {
    u8 pad0[0x240];
    f32 f240;
    f32 f244;
    u8 pad248[4];
    f32 f24C;
    f32 f250;
    f32 f254;
    u8 pad258[0x20C];
    f32 f464;
} Body;

typedef struct {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x2C];
    f32 timer;
} Actor;

s32 func_00581FEC(Actor *self)
{
    f32 *timer = &self->timer;
    Body *b = self->body;
    f32 scale;
    s32 done;
    f32 v;
    if (func_003318A0(timer, *timer) < 0.5f) {
        scale = func_00331948(timer);
        done = 0;
    } else {
        scale = 0.0f;
        done = 1;
    }
    v = scale * b->f464;
    b->f240 = 0;
    b->f244 = 0;
    b->f24C = v;
    b->f254 = v;
    b->f250 = v;
    return done;
}
