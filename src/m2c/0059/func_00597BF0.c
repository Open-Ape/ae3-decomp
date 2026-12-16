#include "common.h"

typedef struct {
    s32 id;
    f32 value;
    s32 count;
} Action;

s32 func_0033F41C(void *, Action *);
s32 func_00343800(void *);

typedef struct {
    u8 pad0[0xD0];
    u128 target;
} Body;

typedef struct {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x10];
    s32 timer;
    u8 pad38[8];
    u128 target;
} Actor;

s32 func_00597BF0(Actor *self)
{
    s32 r = 0;
    Body *b = self->body;
    s32 t = self->timer - 1;
    b->target = self->target;
    self->timer = t;
    if (t <= 0) {
        Action action;
        action.id = func_00343800(b) ? 1 : 0x1D;
        action.value = -1.0f;
        action.count = 8;
        r = func_0033F41C(b, &action);
    }
    return r;
}
