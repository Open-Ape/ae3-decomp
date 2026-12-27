#include "common.h"

extern const void *enemy_Butanko_ApproachMoveContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&enemy_Butanko_ApproachMoveContinuation_vtable) {}
};

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

extern "C" int enemy_ActionMachine_dispatch(void *, int);

struct Param {
    u8 pad[0x1C4];
    f32 unk1C4;
    u8 pad1C8[0x1D0 - 0x1C8];
    f32 unk1D0;
    u8 pad1D4[0x1F8 - 0x1D4];
    f32 unk1F8;
    u8 pad1FC[0x200 - 0x1FC];
    f32 unk200;
    u8 pad204[0x208 - 0x204];
    f32 unk208;
    u8 pad20C[0x21C - 0x20C];
    f32 unk21C;
    u8 pad220[0x258 - 0x220];
    s32 unk258;
};

struct Mover {
    u8 pad[0x4];
    void *body;
    u8 pad8[0x5C - 0x8];
    s32 mode;
    u8 pad60[0x64 - 0x60];
    f32 speed;
    bool b68;
    bool b69;
    u8 pad6A[0x78 - 0x6A];
    Handler *handler;
    u8 pad7C[0x84 - 0x7C];
    u8 steps[1];
};

struct Self {
    u8 pad[0x1C];
    Param *param;
    void *body;
    u8 pad24[0x90 - 0x24];
    Table *table;
    u8 pad94[0x450 - 0x94];
    Mover mover;
    u8 pad4D8[0x73C - 0x4D8];
    f32 unk73C;
    f32 unk740;
    f32 unk744;
    f32 unk748;
    bool unk74C;
    u8 pad74D[0x75C - 0x74D];
    void *unk75C;
    bool unk760;
    u8 pad761[0x76C - 0x761];
    u8 unk76C[1];
};

extern "C" void enemy_Move_begin(Mover *, f32, f32, f32);
extern "C" void Puppet_play(void *, void *, s32, s32);

/* Sets the sight sensor to the reach of an attack and starts movement toward the player with the running animation. */
extern "C" int enemy_Butanko_enterApproach(Self *self)
{
    static Handler handler;
    Param *p = self->param;
    self->unk75C = self->unk76C;
    f32 ang = p->unk21C * 0.017453291f;
    f32 r = p->unk1D0;
    bool z = p->unk258 == 0;
    self->unk740 = r;
    self->unk744 = 40.0f;
    self->unk748 = r;
    self->unk73C = ang;
    self->unk74C = z;
    self->mover.b69 = 1;
    self->mover.body = self->body;
    self->mover.mode = 2;
    self->unk760 = 0;
    enemy_Move_begin(&self->mover, p->unk200, p->unk1F8, p->unk208 * 0.017453291f);
    self->mover.b68 = 0;
    self->mover.speed = self->param->unk1C4;
    self->mover.handler = &handler;
    enemy_ActionMachine_dispatch(self->mover.steps, 3);
    Puppet_play(self->body, self->table->get(4), 0, 0);
    return 0;
}
