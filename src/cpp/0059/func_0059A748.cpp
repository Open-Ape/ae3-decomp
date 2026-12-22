#include "common.h"

struct Name { u8 text[0x20]; };
struct Actor;
struct Settings { u8 pad[0xAC]; f32 time; };
struct Part {
    u8 pad[0x6C];
    Actor *actor;
    s32 kind;
    u8 done, failed, hit;
    f32 f78, f7C;
    s32 delay;
};
struct Hop : Part {
    u8 pad84[0x3C];
    const char *table;
    f32 fC4;
    s32 fC8;
    void **owner;
    f32 fD0;
    s32 fD4;
    f32 fD8;
    f32 rate;
    s32 fE0;
    s128 velocity;
    s16 f100, f102, f104, f106;
};

extern "C" {
extern const char D_0070E878[], D_006B2E48[], D_006B3C88[];
extern Settings *D_00697CF4;
extern void *D_00697200;
extern Hop *D_00697204;
extern f32 D_00635484;
void func_003327B0(Name *, const char *);
void func_0033BE88(Hop *, Name *, Name *, s32);

void func_0059A748(Hop *self, Actor *actor)
{
    Name name;
    func_003327B0(&name, D_0070E878);
    func_0033BE88(self, &name, &name, 0);
    self->rate = 0.333333f;
    self->f78 = 0;
    self->done = 0;
    self->failed = 0;
    self->hit = 0;
    self->velocity = 0;
    self->fC8 = 1;
    self->f7C = 0;
    *(const char **)self = D_006B2E48;
    self->owner = &D_00697200;
    self->fD4 = 0;
    self->table = D_006B3C88;
    self->f100 = -1;
    self->fC4 = 0;
    self->f102 = -1;
    self->f104 = -1;
    self->fD0 = 0;
    self->fD8 = 0;
    self->fE0 = 1;
    self->delay = (s32)(D_00697CF4->time * D_00635484);
    self->f106 = -1;
    self->actor = actor;
    D_00697204 = self;
    self->kind = 4;
}
}
