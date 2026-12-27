#include "common.h"

/* Constructor of a task that owns a name handle. Field names are inferred from the stores and the callers. */
struct State {
    void *handler;
    s32 adjustment;
};

struct Task {
    s32 vt;
    s32 owner;
    State state;
    f32 time;
    void *next; /* matching device: a pointer, so its clear stays behind the stack copy of the handler. */
    s32 source;
    s32 params;
    u8 handle[8];
    s32 object;
    s32 result;
    u8 pad30[0x28];
    u8 flag;
    bool done;
};

extern "C" {
void EntityHandle_constructOrEmpty(void *, void *);
extern u8 monkey_HangingProcess_vtable[];
extern State D_00707630;
}

/* Prepares the common hanging action: the object to hang on, its settings, and whether the monkey stays there after a
 * hit. */
extern "C" void monkey_HangingProcess_construct(Task *self, s32 owner, void *name, s32 object, s32 source, s32 params, u8 flag)
{
    State init;
    void *handler = D_00707630.handler;
    s32 adjustment = D_00707630.adjustment;
    init.handler = handler;
    init.adjustment = adjustment;
    self->state.handler = handler;
    self->owner = owner;
    self->vt = (s32)monkey_HangingProcess_vtable;
    self->source = source;
    self->params = params;
    /* matching device: store the adjustment as a pointer, so it follows the handler store and precedes the table. */
    *(void **)&self->state.adjustment = (void *)adjustment;
    self->time = 0.0f;
    self->next = 0;
    EntityHandle_constructOrEmpty(self->handle, name);
    self->flag = flag;
    self->object = object;
    self->done = false;
    /* matching device: keep the last clear behind the byte store. */
    asm("" : : : "memory");
    self->result = 0;
}
