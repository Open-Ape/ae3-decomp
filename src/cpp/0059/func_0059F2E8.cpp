#include "common.h"

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
/* A 32-byte name seen as characters or as two quadwords.
   matching device: the character view keeps the stores of a copy in place. */
union Name { char text[32]; s128 q[2]; };
struct Model;
struct Owner { u8 pad[0xFC]; Model *model; };
struct State { Owner *owner; };
struct Actor { s32 id; };
struct Timer { s32 w[7]; };
struct Track { s32 w[21]; };
struct Matrix { s128 row[4]; };
struct Self;
struct Listener { const char *vtable; Self *owner; };
struct Self {
    const char *vtable;
    State *state;
    u8 pad08[0x64];
    Actor *actor;
    s32 kind;
    bool done, failed, hit;
    s32 f78, f7C, f80;
    s16 f84, f86;
    s32 pad88;
    s32 f8C, f90;
    u8 pad94[0x1C];
    s128 fB0, fC0;
    u8 padD0[0x30];
    Matrix *joint;
    u8 pad104[0x1C];
    Timer timers[3];
    Track track;
    u8 pad1C8[8];
    s32 f1D0;
    bool f1D4;
    s32 f1D8, f1DC;
    Listener listener;
    s32 f1E8, pad1EC, f1F0;
};

extern "C" {
extern const char D_0070F200[], D_006B3028[], D_006B3068[];
extern const Name D_0070F1C0, D_0070F1E0;
extern Self *D_00697210;
/* matching device: the text is a pointer here and s32 in the definition. */
void func_003327B0(Name *, const char *);
void func_0033BE88(void *, const void *, const void *, s32);
void func_0057FD08(Timer *);
void func_0059FA30(Track *);
s32 func_0023C168(Model *, const Name *);
/* matching device: the result is a matrix pointer here and s32 in the definition. */
Matrix *func_0023CE90(Model *);
/* matching device: the result is s32 here and a pointer in the definition. */
s32 func_0020B704();
/* matching device: the result is s32 here and a pointer in the definition. */
s32 func_00321788(s32, s32);
void *func_00281870();
/* matching device: the result is a pointer here and s32 in the definition. */
void *func_00281994(void *);
/* matching device: the listener is a pointer here and s32 in the definition. */
void func_0027F834(void *, Listener *);
void *func_0028A31C();
s32 func_0028A53C(void *, const Name *);
s32 func_0028A4B0(void *, s32);

void func_0059F2E8(Self *self, Actor *actor)
{
    /* matching device: the address is formed before the first call. */
    Listener *listener = &self->listener;
    Name name;
    func_003327B0(&name, D_0070F200);
    func_0033BE88(self, &name, &name, 0);
    self->actor = actor;
    self->kind = 3;
    self->done = false;
    self->failed = false;
    self->hit = false;
    self->f78 = 0;
    self->f7C = 0;
    self->vtable = D_006B3028;
    self->f80 = 0;
    self->f84 = -1;
    self->f86 = -1;
    self->f8C = 0;
    self->f90 = 0;
    self->fB0 = 0;
    self->fC0 = 0;
    func_0057FD08(&self->timers[0]);
    func_0057FD08(&self->timers[1]);
    func_0057FD08(&self->timers[2]);
    func_0059FA30(&self->track);
    self->f1D4 = false;
    self->f1D8 = 0;
    self->f1DC = 0;
    self->listener.vtable = D_006B3068;
    self->listener.owner = self;
    /* matching device: storing through a pointer keeps the store ahead of the name copy. */
    Self **current = &D_00697210;
    *current = self;
    Model *model = self->state->owner->model;
    Name part;
    part.q[0] = D_0070F1C0.q[0];
    part.q[1] = D_0070F1C0.q[1];
    s32 index = func_0023C168(model, &part);
    self->joint = func_0023CE90(model) + index;
    s32 id = self->actor->id;
    self->f1D0 = func_00321788(id, func_0020B704());
    func_0027F834(func_00281994(func_00281870()), listener);
    part = D_0070F1E0;
    self->f1E8 = func_0028A53C(func_0028A31C(), &part);
    self->f1F0 = func_0028A4B0(func_0028A31C(), self->f1E8);
}
}
