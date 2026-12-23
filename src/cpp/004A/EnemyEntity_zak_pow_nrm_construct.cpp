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
    u8 pad[0x300C];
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
    u8 f58[8];
    void *f60;
    Obj *f64;
    Obj *f68;
    void *f6C;
    Obj *f70;
    u8 pad74[0xC];
    Name name;
    Core *current;
    void *fA4;
    u8 padA8[8];
    Core core;
    Slot slot;
    u8 pad30C8[8];
    bool ready;
};

extern "C" {
extern char D_006CF330[], EnemyEntity_vtable[], D_006A7C00[], EnemyEntity_zak_pow_nrm_vtable[], D_006A7E08[], D_006A8158[];
extern s32 D_0063DA98;
void Entity_construct_base(Obj *, const char *, s32, s32, s32) throw();
void func_004A9160(char *) throw();
void *func_004A7418() throw();
void func_004A7074(void *, Obj *) throw();
void func_004AC8B4(Core **, Slot *) throw();
void *func_004AC87C() throw();
void func_004AC8EC(Core *, Core **) throw();
void func_0018A620() throw();
void func_0019DF48(Core *, Obj *, s32, Name *, const Vec4 *, s32, s32) throw();

void EnemyEntity_zak_pow_nrm_construct(Obj *self, s32 kind, const char *label, const Vec4 *position, s32 arg4, s32 arg5)
{
    Name *slot = &self->name;
    Entity_construct_base(self, D_006CF330, 0x30E0, kind, 4);
    self->vtable = EnemyEntity_vtable;
    func_004A9160((char *)self->f58);
    self->f64 = self;
    self->f60 = D_006A7C00;
    func_004A7074(func_004A7418(), self);
    self->f68 = self;
    self->f70 = self;
    self->vtable = EnemyEntity_zak_pow_nrm_vtable;
    D_0063DA98++;
    self->f6C = D_006A7E08;
    self->current = 0;
    func_004AC8B4(&self->current, 0);
    self->fA4 = func_004AC87C();
    func_004AC8EC(&self->core, &self->current);
    self->slot.buffer = (u8 *)self + 0xC4;
    self->slot.vtable = D_006A8158;
    func_004AC8B4(&self->current, &self->slot);
    self->ready = true;
    func_0018A620();
    Name name(label);
    self->name = name;
    self->position = *position;
    func_0019DF48(&self->core, self, kind, slot, position, arg4, arg5);
    self->current = &self->core;
    self->core.vtable[0xBC / 4](&self->core, (Sink **)&self->current);
}
}
