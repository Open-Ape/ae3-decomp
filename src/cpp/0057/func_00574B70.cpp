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
extern const char D_006B1620[];
Entry *func_0021D898(Table *, u128);
u128 func_00312F18(void *, u128, u128);
}

/* Starts a walk of the actor towards a point. */
extern "C" void func_00574B70(Goal *self, Actor *actor, u128 point, bool near, bool wait)
{
    char buffer[32];
    self->vt = D_006B1620;
    Table *table = actor->table;
    /* matching device: the actor field is written only after the table pointer has been read. */
    asm("" : "+r"(table), "=m"(self->actor));
    self->actor = actor;
    self->state = 0;
    self->timer = 0;
    self->entry = func_0021D898(table, point);
    self->near = near;
    self->wait = wait;
    self->count = 0;
    self->target = func_00312F18(buffer, point, actor->body->position);
}
