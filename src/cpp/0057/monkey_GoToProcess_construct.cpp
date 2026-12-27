#include "common.h"

/* Layouts inferred from the constructor stores and the two lookups. */
struct Body { u8 pad[0x40]; u128 position; };
struct Table;
struct Entry;
struct Actor {
    u8 pad[0x14];
    Body *body;
    u8 pad18[0x10];
    Table *table;
};
struct Goal {
    const void *vt;
    Actor *actor;
    s32 state, timer;
    u128 target;
    Entry *entry;
    bool near, wait;
    s32 count;
};

extern "C" {
extern const char monkey_GoToProcess_vtable[];
Entry *NavGraph_findTriangle(Table *, u128);
u128 MonkeyGround_findAtHeights(void *, u128, u128);
}

/* Starts a walk of the actor towards a point. */
extern "C" void monkey_GoToProcess_construct(Goal *self, Actor *actor, u128 point, bool near, bool wait)
{
    char buffer[32];
    self->vt = monkey_GoToProcess_vtable;
    Table *table = actor->table;
    /* matching device: the actor field is written only after the table pointer has been read. */
    asm("" : "+r"(table), "=m"(self->actor));
    self->actor = actor;
    self->state = 0;
    self->timer = 0;
    self->entry = NavGraph_findTriangle(table, point);
    self->near = near;
    self->wait = wait;
    self->count = 0;
    self->target = MonkeyGround_findAtHeights(buffer, point, actor->body->position);
}
