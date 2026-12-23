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
    u8 pad[0xCDC];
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
    void *f68;
    Obj *f6C;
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
extern char D_006CF330[], EnemyEntity_vtable[], D_006A7C00[], EnemyEntity_zak_shi_nrm_vtable[], D_006A7D60[], D_006A8140[];
extern s32 D_0063DA98;
void Entity_construct_base(Obj *, const char *, s32, s32, s32) throw();
void func_004A9160(char *) throw();
void *func_004A7418() throw();
void func_004A7074(void *, Obj *) throw();
void func_004AD5F4(Core **, Slot *) throw();
void *func_004AD5BC() throw();
void func_004AD62C(Core *, Core **) throw();
void func_0018A620() throw();
void func_001A2440(Core *, Obj *, s32, Name *, const Vec4 *, s32, s32) throw();

void EnemyEntity_zak_shi_nrm_construct(Obj *self, s32 kind, const char *label, const Vec4 *position, s32 arg4, s32 arg5)
{
    Name *slot = &self->name;
    Entity_construct_base(self, D_006CF330, 0xDB0, kind, 4);
    self->vtable = EnemyEntity_vtable;
    func_004A9160((char *)self->f58);
    self->f64 = self;
    self->f60 = D_006A7C00;
    func_004A7074(func_004A7418(), self);
    self->f6C = self;
    self->f70 = self;
    self->vtable = EnemyEntity_zak_shi_nrm_vtable;
    D_0063DA98++;
    self->f68 = D_006A7D60;
    self->current = 0;
    func_004AD5F4(&self->current, 0);
    self->fA4 = func_004AD5BC();
    func_004AD62C(&self->core, &self->current);
    self->slot.buffer = (u8 *)self + 0xB8;
    self->slot.vtable = D_006A8140;
    func_004AD5F4(&self->current, &self->slot);
    self->ready = true;
    func_0018A620();
    Name name(label);
    self->name = name;
    self->position = *position;
    func_001A2440(&self->core, self, kind, slot, position, arg4, arg5);
    self->current = &self->core;
    self->core.vtable[0xB8 / 4](&self->core, (Sink **)&self->current);
}
}
