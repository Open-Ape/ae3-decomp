#include "common.h"

typedef struct Actor {
    u8 pad[0x475];
    u8 flags;
    u8 pad476[7];
    u8 busy;
    u8 pad47E[0xE];
    s32 state;
} Actor;

typedef struct Obj {
    u8 pad[0x20];
    Actor *actor;
} Obj;

extern void *func_00333E84(Actor *, f32);
extern void *func_0033D5B4(Obj *);

void *func_00324DE4(Obj *o)
{
    Actor *a = o->actor;
    u8 flags = a->flags;

    if ((flags & 0xB) && !(a->state & 0x2000) && !a->busy) {
        f32 speed = 0.25f;
        if (!(flags & 2))
            speed = 0.2f;
        return func_00333E84(a, speed);
    }
    return func_0033D5B4(o);
}
