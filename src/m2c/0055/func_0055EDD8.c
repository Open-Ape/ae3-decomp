#include "common.h"

/* Layout shared with func_0055EEB0, func_0055EFA0 and func_0055F20C. The state holds the function and adjustment of
   the next step. The pointer types are guesses taken from the store order. */
typedef struct { u8 pad[0x3B8]; s32 slot; } Character;
typedef struct { u8 pad[8]; char *model; } Actor;
typedef struct { void *first; s32 second; } State;
/* matching device: the constant names its pointer with the actor type, so the actor store waits for its load. */
typedef struct { Actor *first; s32 second; } StateSource;
typedef struct {
    const u8 *vt;
    Actor *actor;
    State state;
    s16 *f10;
    s16 *f14;
    _Bool waiting;
    s32 slot;
    void *f20;
    s32 f24;
    void *node;
    _Bool done;
    u8 pad2D[0x37];
    f32 time;
} Action;

extern StateSource D_00705340;
extern const u8 D_006B0F00[];
extern u8 D_00649910[];
Character *func_003177D0(void *);

static inline _Bool closed(s32 slot)
{
    return D_00649910[slot + 0xCC] ^ 1;
}

void func_0055EDD8(Action *self, Actor *actor, _Bool waiting, void *node, void *a, s32 b)
{
    State state;
    s32 slot;
    char *name;

    state.first = D_00705340.first;
    state.second = D_00705340.second;
    self->state.first = state.first;
    self->state.second = state.second;
    self->vt = D_006B0F00;
    self->actor = actor;
    self->f10 = 0;
    self->f14 = 0;
    self->waiting = waiting;
    /* matching device: form the name address in two steps, which keeps it out of the argument register. */
    name = actor->model;
    name += 0x20;
    slot = func_003177D0(name)->slot;
    self->f20 = a;
    self->f24 = b;
    self->node = node;
    self->done = 0;
    self->slot = slot;
    self->time = 0;
    if (waiting && !closed(slot))
        self->waiting = 0;
}
