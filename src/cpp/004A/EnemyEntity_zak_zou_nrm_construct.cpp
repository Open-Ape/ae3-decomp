#include "common.h"
#include "m2c_macros.h"

// Constructor body: base Entity_construct_base, listener and core members, then the core is started through its vtable.

struct Name {
    u128 a, b;
    Name(const char *s) throw();
};

struct Vec4 { u128 q; };
struct Sink;
struct Core {
    s32 (**vtable)(Core *, Sink **);
    u8 pad[0x35CC];
};
struct Slot {
    void *vtable;
    void *buffer;
};

struct Obj {
    void *vtable;
    u8 pad04[0x2C];
    Vec4 position;
    u8 pad40[0x18];
    Obj *owner;
    void *first;
    Obj *peer;
    void *second;
    bool active;
    s32 low, high, count;
    bool done;
    Name name;
    Core *current;
    M2C_UNK **resource;
    u8 pad[8];
    Core core;
    Slot slot;
    u8 tail[8];
    bool ready;
};

extern "C" {
extern char D_006CF330[], EnemyEntity_zak_zou_nrm_vtable[], D_006A7E68[], D_006A7E50[], D_006A8170[];
void Entity_construct_base(Obj *, const char *, s32, s32, s32) throw();
void func_004ABB8C(Core **, Slot *) throw();
M2C_UNK **func_004ABB54() throw();
void func_004ABBC4(Core *, Core **) throw();
void func_0018A620() throw();
void func_001B3964(Core *, Obj *, s32, Name *, const Vec4 *, s32, s32) throw();

void EnemyEntity_zak_zou_nrm_construct(Obj *self, s32 kind, const char *label, const Vec4 *position, s32 arg4, s32 arg5)
{
    Name *slot = &self->name;
    Entity_construct_base(self, D_006CF330, 0x36A0, kind, 4);
    self->vtable = EnemyEntity_zak_zou_nrm_vtable;
    self->owner = self;
    self->first = D_006A7E68;
    self->peer = self;
    self->second = D_006A7E50;
    self->active = false;
    self->high = 9;
    self->low = 9;
    self->count = 0;
    self->done = false;
    self->current = 0;
    func_004ABB8C(&self->current, 0);
    self->resource = func_004ABB54();
    func_004ABBC4(&self->core, &self->current);
    self->slot.buffer = (u8 *)self + 0xB8;
    self->slot.vtable = D_006A8170;
    func_004ABB8C(&self->current, &self->slot);
    self->ready = true;
    func_0018A620();
    Name name(label);
    self->name = name;
    self->position = *position;
    func_001B3964(&self->core, self, kind, slot, position, arg4, arg5);
    self->current = &self->core;
    self->core.vtable[0xB4 / 4](&self->core, (Sink **)&self->current);
}
}
