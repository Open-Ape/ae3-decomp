#include "common.h"

/* Inferred from the 0x180-byte allocation and the model setup calls. */
struct Model {
    u8 pad[0x10];
    void *owner;
    u8 pad14[0xC];
    s32 resource;
    u8 pad24[0x5C];
    s128 position;
    u8 pad90[0x11];
    bool flagA1;
    u8 padA2[6];
    s32 value;
    bool flagAC;
    u8 padAD[15];
    bool flagBC;
    u8 padBD[0x60];
    bool flag11D;
};
struct Object {
    u8 pad[4];
    void *parent;
    u8 pad8[4];
    Model *model;
    s128 position;
    const u8 *id;
    u8 pad24[0x2F0];
    Model *primary;
    u8 data[0x48];
    Model *secondary;
    u8 pad364[0x5C];
    f32 time;
};
struct Name { s128 a, b; };
extern "C" {
Model *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
void Puppet_construct(Model *, void *, s128, s128, Name *, Name *);
void Puppet_addShapes(Model *, Name *);
void Puppet_setCulling(Model *, s32);
void Puppet_setDetailRange(Model *, s32, f32, f32);
s32 enemy_System_getAnimAttributeTable();
void Puppet_reserveSounds(Model *, s32);
void Puppet_reserveEffects(Model *, s32);
}

/* Creates the shield puppet, attaches its shapes and actions, reserves sound and effect slots, and stores the initial
 * durability. */
extern "C" void enemy_Shield_initialize(Object *self, void *parent, Name *mode, const void *key,
                              const s128 *a, const s128 *b, const s128 *pos, s32 value, s32 time)
{
    /* matching device: preserve the fourth argument in fp through model initialization. */
    register const void *id asm("fp") = key;
    self->parent = parent;
    self->position = *pos;
    /* matching device: keep the allocated model in s1 through initialization. */
    register Model *m asm("s1") = _Znwj(0x180);
    /* matching device: finish the allocation before creating the name. */
    asm("" : "+r"(m));
    Name name;
    Octaword_fromText(&name, 0);
    Puppet_construct(m, parent, *a, *b, mode, &name);
    m->flagBC = true;
    m->position = *pos;
    self->model = m;
    m->flag11D = 0;
    Puppet_addShapes(m, mode);
    Puppet_setCulling(self->model, 1);
    Puppet_setDetailRange(self->model, 0, 0.0f, 1000.0f);
    self->model->resource = enemy_System_getAnimAttributeTable();
    self->model->flagAC = 0;
    Puppet_reserveSounds(self->model, 2);
    Puppet_reserveEffects(self->model, 2);
    Model *obj = self->model;
    self->id = (const u8 *)id;
    obj->value = value;
    self->secondary = obj;
    self->primary = obj;
    obj->owner = self->data;
    self->time = time;
    obj->flagA1 = false;
}
