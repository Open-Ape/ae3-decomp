#include "common.h"

/* Field types inferred from the two member-pointer tests and virtual calls. */
struct Node { u8 pad[0x40]; u128 key; };
struct Owner { void *vt; s32 id; u8 pad[12]; Node *node; };
struct Resource { u8 pad[0x48]; void *data; };
struct Task { virtual ~Task(); virtual void check(); virtual void run(); };
struct Effect {
    typedef void (*Start)(Effect *, s32, s32, s32, u128);
    Start *vt;
};
struct Handle { s32 id; };
struct Action;
typedef void (Action::*Handler)();
struct Action {
    void *vt;
    Owner *owner;
    Handler handler;
    Task *task;
    s32 pad14;
    Resource *resource;
    u8 pad1C[0x14];
    Handle handle;
};

extern "C" {
extern Handler D_00705448, D_00705480;
s32 EntityHandle_isValid(Handle *);
Effect *func_0020B468(Handle *);
void *entities_find_0020B130(void *);
s32 EntityHandle_assign(Handle *, void *);

/* matching device: materialize member-pointer equality before inverting the result. */
static inline bool different(Action *self, const Handler &other)
{
    s32 same = (self->handler == other);
    return !same;
}

void func_00560748(Action *self)
{
    if (different(self, D_00705448) && different(self, D_00705480)) {
        if (!EntityHandle_isValid(&self->handle))
            EntityHandle_assign(&self->handle, entities_find_0020B130(self->resource->data));
    } else {
        EntityHandle_assign(&self->handle, 0);
    }
    if (EntityHandle_isValid(&self->handle)) {
        s32 id = self->owner->id;
        u128 key = self->owner->node->key;
        Effect *effect = func_0020B468(&self->handle);
        effect->vt[5](effect, id, 0, 0, key);
    }
    if (self->task)
        self->task->run();
}
}
