/* matching device: --param max-pending-list-length=1 orders the two virtual receiver loads. */
#include "common.h"

typedef struct Receiver Receiver;
struct Receiver { s32 (**vt)(Receiver *); };
typedef struct {
    u8 pad[0xD8];
    s32 a, b, c, d;
    u8 gap[0x3C];
    s32 e, f, g, h;
} Counters;

/* Inferred from the subobject passed to 0017C39C and the two reset calls. */
typedef struct {
    u8 pad[0xE4];
    Counters *counters;
    u8 gap[0x5C];
    u32 state;
    Receiver *receiver;
    u8 gap14C[0x39];
    u8 active;
    u8 gap186[0x62A];
    u8 first[0x1C], second[0x1C];
} Actor;
typedef struct { void *vt; Actor *actor; } Object;

int func_0017C39C(void *, s32);
void func_00199BB0(void *, s32, u8);

/* matching device: reload the call argument separately from the vtable lookup. */
static inline s32 current(Actor *actor)
{
    Receiver *obj = actor->receiver;
    return obj->vt[2](*(Receiver *volatile *)&actor->receiver);
}

void func_004B1F7C(Object *self, u8 flag)
{
    /* matching device: test the masked byte in the incoming register. */
    register s32 enabled asm("a1") = flag;
    if (enabled) {
        if (current(self->actor) != 15) {
            Actor *actor = self->actor;
            Counters *p = actor->counters;
            p->g = 0;
            p->b = 0;
            p->a = 0;
            p->d = 0;
            p->c = 0;
            p->f = 0;
            p->e = 0;
            p->h = 0;
            func_00199BB0(actor->first, 1, 1);
            func_00199BB0(self->actor->second, 1, 1);
            Actor *currentActor = self->actor;
            s32 next = 15;
            currentActor->active = 1;
            void *state = &currentActor->state;
            func_0017C39C(state, next);
        }
    } else if (current(self->actor) == 15) {
        Actor *actor = self->actor;
        actor->active = 0;
        func_0017C39C(&actor->state, 16);
    }
}
