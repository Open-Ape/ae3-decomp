#include "common.h"

/* Layout shared with monkey_RopeProcess_mountRope, monkey_RopeProcess_turn and monkey_RopeProcess_moveToPoint. The state holds the function and adjustment of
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
extern const u8 monkey_RopeProcess_vtable[];
extern u8 playerStatus[];
Character *monkeyProfile_find(void *);

static inline _Bool closed(s32 slot)
{
    return playerStatus[slot + 0xCC] ^ 1;
}

/* Constructor: keeps the path along the rope and, for ROPE2, whether the monkey must fall once its partner has been
 * caught. */
void monkey_RopeProcess_construct(Action *self, Actor *actor, _Bool waiting, void *node, void *a, s32 b)
{
    State state;
    s32 slot;
    char *name;

    state.first = D_00705340.first;
    state.second = D_00705340.second;
    self->state.first = state.first;
    self->state.second = state.second;
    self->vt = monkey_RopeProcess_vtable;
    self->actor = actor;
    self->f10 = 0;
    self->f14 = 0;
    self->waiting = waiting;
    /* matching device: form the name address in two steps, which keeps it out of the argument register. */
    name = actor->model;
    name += 0x20;
    slot = monkeyProfile_find(name)->slot;
    self->f20 = a;
    self->f24 = b;
    self->node = node;
    self->done = 0;
    self->slot = slot;
    self->time = 0;
    if (waiting && !closed(slot))
        self->waiting = 0;
}
