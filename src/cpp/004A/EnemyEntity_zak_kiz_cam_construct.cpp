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
    u8 pad[0x9AC];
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
    u8 pad5C[4];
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
extern char D_006CF330[], EnemyEntity_zak_kiz_cam_vtable[], D_006A81E8[];
void Entity_construct_base(Obj *, const char *, s32, s32, s32) throw();
void func_004A933C(Core **, Slot *) throw();
M2C_UNK **func_004A9304() throw();
void func_004A9374(Core *, Core **) throw();
void func_0018A620() throw();
void func_0019AC10(Core *, Obj *, s32, Name *, const Vec4 *, s32, s32) throw();

void EnemyEntity_zak_kiz_cam_construct(Obj *self, s32 kind, const char *label, const Vec4 *position, s32 arg4, s32 arg5)
{
    Name *slot = &self->name;
    Entity_construct_base(self, D_006CF330, 0xA60, kind, 4);
    self->vtable = EnemyEntity_zak_kiz_cam_vtable;
    self->owner = self;
    self->current = 0;
    func_004A933C(&self->current, 0);
    self->resource = func_004A9304();
    func_004A9374(&self->core, &self->current);
    self->slot.buffer = (u8 *)self + 0xA4;
    self->slot.vtable = D_006A81E8;
    func_004A933C(&self->current, &self->slot);
    self->ready = true;
    func_0018A620();
    Name name(label);
    self->name = name;
    self->position = *position;
    func_0019AC10(&self->core, self, kind, slot, position, arg4, arg5);
    self->current = &self->core;
    self->core.vtable[0x68 / 4](&self->core, (Sink **)&self->current);
}
}
