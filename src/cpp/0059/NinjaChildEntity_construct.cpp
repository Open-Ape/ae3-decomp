#include "game/entity/NinjaChildEntity.h"
#include "m2c_ee_packed.h"

/* Layouts inferred from the constructor's stores and calls. Field names are guesses. */
typedef simd::Octaword Name;
struct Clip { s128 data[3]; };
/* The side keeps its own type, so its store is independent of the integer fields. */
enum Side { LEFT, RIGHT };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };
struct Skeleton { u8 pad[8]; void *root; };
struct Pose { u8 pad[4]; Skeleton *skeleton; };
struct Figure { u8 pad0[4]; Pose *pose; u8 pad8[0x68]; };

extern "C" {
extern f32 D_00635484;
extern const char NinjaChildEntity_vtable[], D_0070D158[], D_0070D160[], D_0070CF28[], D_0070D170[];
Name Octaword_fromText(const char *);
Name func_00350D00(s32, const char *);
void Entity_construct_base(NinjaChildEntity *, const char *, s32, const Name *, s32);
void func_0033BFB8(Figure *, const Name &, const Name &, s32);
void func_003554D4(NinjaChildVectorTrack *);
void func_0031C628(void **, u32);
void func_003529DC(void **, u32);
f32 func_0044C3A8(s128);
s32 func_00350FA8(Clip *, const char *);
void *func_0031B15C(void *);
Node *func_0031AF8C(void *, Clip *, s32, f32);
void *_Znwj(u32);
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert the new Y before restoring the upper pair. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

extern "C" void NinjaChildEntity_construct(NinjaChildEntity *self, void *owner, s32 index, s128 position, bool right)
{
    {
        Name name = Octaword_fromText(D_0070D158);
        Entity_construct_base(self, D_0070D160, sizeof(NinjaChildEntity), &name, 2);
    }
    *(const char **)self = NinjaChildEntity_vtable;
    self->owner = owner;
    Figure *figure = (Figure *)_Znwj(sizeof(Figure));
    func_0033BFB8(figure, func_00350D00(3, D_0070D158), Octaword_fromText(D_0070CF28), 2);
    self->model = figure;
    func_003554D4(&self->path);
    func_0031C628(self->items, 2);
    func_003529DC(self->tracks, 2);
    self->index = index;
    self->lives = 3;
    self->serial = 0;
    self->safeTime = 0.0f;
    self->f378 = false;
    self->delay = 0;
    *(s128 *)&self->position = position;
    s128 flat = SetY(position, 0.0f);
    *(s128 *)&self->path.start = *(s128 *)&self->path.end = *(s128 *)&self->path.value = flat;
    self->path.time = self->path.duration = 0.0f;
    f32 y = func_0044C3A8(position);
    self->height.start = self->height.end = self->height.value = y;
    self->height.time = self->height.duration = 0.0f;
    Clip clip;
    func_00350FA8(&clip, D_0070D170);
    func_0031AF8C(func_0031B15C(((Figure *)self->model)->pose->skeleton->root), &clip, 5, 1.0f)->part->enabled = 1;
    *(Side *)&self->mode = right ? RIGHT : LEFT;
    self->time = 0.0f;
    self->wait = (s32)((index * 0.166667f + 0.24f) * D_00635484);
    self->warning = (s32)(D_00635484 * 0.5f);
}
