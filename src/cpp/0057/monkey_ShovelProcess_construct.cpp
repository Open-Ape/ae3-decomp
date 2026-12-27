#include "common.h"

/* Layouts are inferred from the initial stores and the two resource calls. The pointer and integer
 * types matter: they decide which loads and stores the compiler may reorder. */
struct State { void *handler; s32 adjustment; };
/* matching device: the unused local copy stores its words with the opposite types. */
struct StateWords { s32 handler; void *adjustment; };
struct Source {
    u8 pad0[0x20];
    u128 position;
    u8 pad30[0x18];
    char *data;
};
struct Slot { void *item; };
struct Task;
struct Action {
    void *vtable;
    s32 actor;
    State state;
    Task *task;
    s32 unk14;
    void *resource;
    Slot slot;
    u128 position;
    f32 value;
    bool flag;
    s128 unk40, unk50;
    void *unk60;
    u128 unk70;
    s64 serial;
    s64 unk88;
    bool started;
};

extern "C" {
extern State D_00708820;
extern char monkey_ShovelProcess_vtable[];
extern s64 D_006A2F28;
extern s32 stagePlaceholders;
void TriggerWatch_construct(Slot *);
void TriggerWatch_setName(Slot *, char *);
void *PlaceholderTable_find(s32, char *);
f32 atoff(const char *);
}

static inline s64 nextSerial()
{
    s64 id = D_006A2F28++;
    return id;
}

/* Constructs the action from its named resource and places it at the target. */
extern "C" void monkey_ShovelProcess_construct(Action *self, s32 actor, Source *name, Source *target)
{
    void *handler = D_00708820.handler;
    s32 adjustment = D_00708820.adjustment;
    StateWords next = { (s32)handler, (void *)adjustment };
    self->state.handler = handler;
    self->state.adjustment = adjustment;
    self->actor = actor;
    self->vtable = monkey_ShovelProcess_vtable;
    self->task = 0;
    self->unk14 = 0;
    TriggerWatch_construct(&self->slot);
    self->flag = false;
    self->unk60 = 0;
    self->unk40 = 0;
    self->serial = nextSerial();
    u128 zero;
    /* matching device: a second quadword zero, made after the serial number is stored. */
    asm("por %0,$0,$0" : "=r"(zero) : "m"(self->serial));
    self->unk70 = zero;
    self->started = false;
    self->unk50 = 0;
    self->resource = PlaceholderTable_find(stagePlaceholders, name->data);
    self->value = atoff(name->data + 0x20);
    char *data = target->data;
    self->position = target->position;
    TriggerWatch_setName(&self->slot, data);
}
