/* Enter the requested state: remember it, reset the per-state timers and bind the state's handler into the
 * owner's current callback slot. */
#include "common.h"

struct Actor;
struct Owner;
typedef void (Actor::*Handler)(Owner *);

struct Slot {
    Handler pmf;
    Actor *obj;
    s32 pad;
};

struct Owner {
    u8 pad0[0x40];
    s32 cur;
    s32 n[8];
    s32 a[8][8];
    s32 b[8][8];
    s32 kind[8];
    Slot slot[8];
};

struct Actor {
    u8 pad0[0x2A0];
    s32 state;
    s32 prev;
    s32 req;
    s32 next;
    u8 pad2B0[4];
    s32 x2B4;
    u8 pad2B8[0x2D1C - 0x2B8];
    s32 x2D1C;
};

extern "C" {
extern Handler ApeFistChar_StateCallbacks[];
void ApeFistChar_changeState(Actor *self, s32 req, Owner *o);
}

static inline void Bind(Owner *o, Handler h)
{
    s32 i = o->cur;
    o->kind[i] = 2;
    s32 k = o->n[i];
    o->a[i][k] = 0;
    o->b[i][k] = 0;
    u8 *e = (u8 *)o + i * 16;
    *(Handler *)(e + 0x284) = h;
}

void ApeFistChar_changeState(Actor *self, s32 req, Owner *o)
{
    if (req == -1) {
        if (self->req == 0) {
            return;
        }
    } else {
        self->req = req;
    }
    self->state = self->req;
    if (self->state != 6) {
        self->x2D1C = 0;
        self->x2B4 = -1;
    }
    self->prev = self->next;
    self->req = 0;
    Bind(o, ApeFistChar_StateCallbacks[self->state]);
}
