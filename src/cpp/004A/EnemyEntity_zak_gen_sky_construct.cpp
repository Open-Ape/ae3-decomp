#include "common.h"

// Constructor body: base Entity_construct_base, listener and core members, then the core is started through its vtable.

struct Name {
    u128 a, b;
    Name(const char *s) throw();
};

struct Vec4 { u128 q; };
struct Sink;
struct Core {
    s32 (**vtable)(Core *, Sink **);
    u8 pad[0x301C];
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
    void *f58;
    Obj *f5C;
    void *f60;
    Obj *f64;
    u8 pad68[8];
    Name name;
    Core *current;
    void *f94;
    u8 pad98[8];
    Core core;
    Slot slot;
    u8 pad30C8[8];
    bool ready;
};

extern "C" {
extern char D_006CF330[], EnemyEntity_zak_gen_sky_vtable[], D_006A7ED0[], D_006A7EB0[], D_006A8188[];
void Entity_construct_base(Obj *, const char *, s32, s32, s32) throw();
void func_004AAA70(Core **, Slot *) throw();
void *func_004AAA38() throw();
void func_004AB290(Core *, Core **) throw();
void func_0018A620() throw();
void func_00196444(Core *, Obj *, s32, Name *, const Vec4 *, s32, s32) throw();

void EnemyEntity_zak_gen_sky_construct(Obj *self, s32 kind, const char *label, const Vec4 *position, s32 arg4, s32 arg5)
{
    Name *slot = &self->name;
    Entity_construct_base(self, D_006CF330, 0x30E0, kind, 4);
    self->vtable = EnemyEntity_zak_gen_sky_vtable;
    self->f58 = D_006A7ED0;
    self->f5C = self;
    self->f60 = D_006A7EB0;
    self->f64 = self;
    self->current = 0;
    func_004AAA70(&self->current, 0);
    self->f94 = func_004AAA38();
    func_004AB290(&self->core, &self->current);
    self->slot.buffer = (u8 *)self + 0xAC;
    self->slot.vtable = D_006A8188;
    func_004AAA70(&self->current, &self->slot);
    self->ready = true;
    func_0018A620();
    Name name(label);
    self->name = name;
    self->position = *position;
    func_00196444(&self->core, self, kind, slot, position, arg4, arg5);
}
}
