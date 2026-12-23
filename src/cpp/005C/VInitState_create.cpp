#include "common.h"

/* The copied settings and the four equal-sized entries are inferred from the initialization loop and calls. */
struct Settings { u128 data[19]; };
struct Entry { u128 data[7]; };
struct Name { u128 lo, hi; };
struct EntityState { const char *vt; u8 pad[0x3C]; };
struct Self {
    const char *vt;
    u8 flag;
    s32 id;
    void *manager;
    Settings settings;
    Entry entries[4];
    s16 first, second;
    s32 count;
    u8 active;
};

extern "C" {
extern const char D_006B45F8[], VInitState_vtable[], D_007168D0[];
void func_00379864(Entry *);
void func_00378AEC(void *, Self *);
Name Octaword_fromText(const char *);
void EntityState_construct_base(EntityState *, const Name &);
void EntityStateMachine_change(void *, EntityState *);
}

extern "C" void VInitState_create(Self *self, s32 id, const Settings *settings)
{
    self->id = id;
    self->flag = 0;
    self->vt = D_006B45F8;
    self->settings = *settings;
    func_00379864(&self->entries[0]);
    func_00379864(&self->entries[1]);
    func_00379864(&self->entries[2]);
    func_00379864(&self->entries[3]);
    self->second = self->first = -1;
    self->count = 0;
    self->active = 0;
    void *manager = ::operator new(4);
    func_00378AEC(manager, self);
    self->manager = manager;
    EntityState *listener = (EntityState *)::operator new(sizeof(EntityState));
    EntityState_construct_base(listener, Octaword_fromText(D_007168D0));
    listener->vt = VInitState_vtable;
    EntityStateMachine_change(self->manager, listener);
}
