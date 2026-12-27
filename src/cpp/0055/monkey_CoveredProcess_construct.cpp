#include "common.h"

/* Layout inferred from the constructor and from the sibling action at monkey_CityProcess_construct. The two values are passed on
   to the task; their types are guesses, chosen so that neither store waits for the other fields. */
struct Name { u128 lo, hi; };
struct Task {
    virtual ~Task();
};
/* matching device: an enum keeps the mask store independent of the int stores. */
enum Mask { MASK_ACTION = -9, MASK_ALL = -1 };
struct Body { u8 pad[0xA4]; Mask mask; };
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    const void *vt;
    Actor *actor;
    u8 pad8[8];
    Name name;
    s32 first;
    void *second;
    Task *task;
    s32 f3C;
    bool started;
    u8 pad41[0xF];
    u128 direction;
    u128 position;
    void *f70;
    u8 pad74[0xC];
    u128 key;
    u64 serial;
};

extern u64 D_006A2F28;
extern const u8 monkey_CoveredProcess_vtable[];
extern "C" Task *monkeyProcess_createNormal(Actor *, s32, s32, void *, s32);

/* Prepares the behaviour of a monkey hidden in a cover, inside of which it behaves normally; probably hides one part
 * of its model. */
extern "C" void monkey_CoveredProcess_construct(Action *self, Actor *actor, Name &name, s32 kind, s32 first, void *second)
{
    u64 serial = D_006A2F28++;
    self->actor = actor;
    self->vt = monkey_CoveredProcess_vtable;
    self->name = name;
    self->first = first;
    self->second = second;
    self->task = 0;
    self->f3C = 0;
    self->started = false;
    self->direction = 0;
    self->position = 0;
    self->f70 = 0;
    self->key = 0;
    self->serial = serial;
    actor->body->mask = MASK_ACTION;
    Task *task = monkeyProcess_createNormal(actor, kind, first, second, 0);
    delete self->task;
    self->task = task;
}
