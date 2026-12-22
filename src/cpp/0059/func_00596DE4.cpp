#include "common.h"

struct Name {
    s128 q[2];
};

/* A 32-byte name seen as characters or as two quadwords. */
union NameData {
    char text[32];
    s128 q[2];
};

struct Actor;
struct Item;
struct Model;

struct Owner {
    u8 pad[0xFC];
    Model *model;
};

struct State {
    Owner *owner;
};

struct Part {
    const char *vtable;
    State *state;
    u8 pad08[0x64];
    Actor *actor;
    s32 kind;
    u8 done, failed, hit;
    f32 f78, f7C;
};

/* Field names are inferred. */
struct Club : Part {
    Name joint;
    Owner *owner;
    f32 fA4, fA8, fAC, fB0, fB4, fB8;
    s32 padBC;
    Item *items[2];
    u8 padC8[8];
    s32 top, bottom;
};

extern "C" {
extern const char D_0070E1A0[], D_006B2B68[];
extern Name D_0070E140, D_0070E160, D_0070E180;
extern Club *D_006971D8;
void func_003327B0(Name *, const char *);
void func_0033BE88(Club *, Name *, Name *, s32);
void func_0031C628(Item **, u32);
s32 func_0023C168(Model *, const NameData *);

/* Looks up a part of the model by a copy of its name. */
static inline s32 find(Model *model, const Name &source)
{
    /* matching device: the character view of the copy keeps its stores after the store of D_006971D8 */
    NameData name;
    s128 a = source.q[0], b = source.q[1];
    name.q[0] = a;
    name.q[1] = b;
    return func_0023C168(model, &name);
}

void func_00596DE4(Club *self, Actor *actor)
{
    Name name;
    func_003327B0(&name, D_0070E1A0);
    func_0033BE88(self, &name, &name, 0);
    f32 zero;
    self->done = 0;
    self->failed = 0;
    self->hit = 0;
    self->f7C = 0;
    self->owner = 0;
    self->f78 = 0;
    /* matching device: volatile makes the zero come back from memory, as in retail */
    zero = *(volatile f32 *)&self->f78;
    self->fA8 = zero;
    self->fA4 = zero;
    self->kind = 1;
    self->actor = actor;
    self->vtable = D_006B2B68;
    self->fB0 = zero;
    self->fAC = zero;
    self->fB8 = zero;
    self->fB4 = zero;
    func_0031C628(self->items, 2);
    /* The empty constructor loop over the two items. */
    s32 i = 1;
    while (--i != -1) {
    }
    /* matching device: storing through a pointer keeps the compiler from proving that the name copy is elsewhere */
    Club **current = &D_006971D8;
    *current = self;
    Model *model = self->state->owner->model;
    self->top = find(model, D_0070E140);
    self->bottom = find(model, D_0070E160);
    s128 a = D_0070E180.q[0];
    s128 b = D_0070E180.q[1];
    self->joint.q[0] = a;
    self->joint.q[1] = b;
    self->owner = self->state->owner;
    self->fB0 = 0.25f;
    self->fB8 = 0.5f;
}
}
