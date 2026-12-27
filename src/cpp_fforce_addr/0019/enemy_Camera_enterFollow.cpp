#include "common.h"

extern const void *enemy_Camera_FollowMoveContinuation_vtable;

struct Handler {
    const void *vt;
};

extern s8 D_00733550;
extern Handler D_00733558;

struct Table {
    u8 pad[0x38];
    s32 *entries;
    int count;
    s32 get(int i) const { return i < count ? entries[i] : 0; }
};
extern "C" int enemy_ActionMachine_dispatch(void *, int);

struct Param {
    u8 pad[0x1C0];
    f32 unk1C0;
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
    f32 unk220;
    u8 pad224[0x258 - 0x224];
    s32 unk258;
};

struct Mover {
    u8 pad[0x4];
    void *body;
    u8 pad8[0x5C - 0x8];
    s32 mode;
    u8 pad60[0x64 - 0x60];
    f32 speed;
    u8 b68;
    bool b69;
    u8 pad6A[0x78 - 0x6A];
    Handler *handler;
    u8 pad7C[0x84 - 0x7C];
    u8 steps[1];
};

typedef int Words __attribute__((vector_size(16)));
/* matching device: word vectors keep the name stores between the timer and reset stores. */
struct Name { Words a, b; };
struct SourceName { s128 a, b; };
struct Body {
    u8 pad[0x40];
    s128 pos;
};

/* matching device: not const, so the position store follows the name loads. */
extern SourceName D_006D26C0;
extern "C" s32 enemySound_playAt(s32 *, Name *, s128 *, f32);

struct Self {
    u8 pad0[0x18];
    Param *param;
    Body *body;
    u8 pad20[0x70];
    Table *table;
    u8 pad94[0x36C];
    Mover mover;
    u8 pad488[0x1A0];
    f32 angle;
    f32 x;
    f32 y;
    f32 z;
    bool flag;
    u8 pad639[0xF];
    void *current;
    bool active;
    u8 pad64D[0xB];
    u8 steps[1];
    u8 pad659[0x183];
    f32 unk7DC;
    u8 pad7E0[0x4];
    s32 unk7E4;
    u8 pad7E8[0x18C];
    s32 handle;
};

extern "C" void enemy_Move_begin(Mover *, f32, f32, f32);
extern "C" void Puppet_play(void *, s32, u32, s32);

/* Configures sight and movement for following the target, starts the walking motion and zoom sound and sets a five-
 * second delay. */
extern "C" int enemy_Camera_enterFollow(Self *self)
{
    f32 limitValue = 40.0f;
    if (!D_00733550) {
        /* matching device: set the guard before the handler table. */
        *(volatile s8 *)&D_00733550 = 1;
        D_00733558.vt = &enemy_Camera_FollowMoveContinuation_vtable;
    }
    Handler &handler = D_00733558;
    Param *p = self->param;
    self->current = self->steps;
    f32 ang = p->unk21C * 0.01745329052f;
    f32 left = p->unk220;
    f32 right = p->unk1C0;
    bool z = p->unk258 == 0;
    self->x = left;
    self->y = limitValue;
    self->z = right;
    self->angle = ang;
    self->flag = z;
    self->mover.b69 = 1;
    self->mover.body = self->body;
    self->mover.mode = 2;
    self->active = 0;
    enemy_Move_begin(&self->mover, p->unk200, p->unk1F8, p->unk208 * 0.01745329052f);
    self->mover.speed = 0.0f;
    self->mover.b68 = 0;
    self->mover.handler = &handler;
    enemy_ActionMachine_dispatch(self->mover.steps, 3);
    Puppet_play(self->body, self->table->get(4), 0, 0);
    Name name;
    s128 pos = self->body->pos;
    self->unk7DC = 5.0f;
    name.a = (Words)D_006D26C0.a;
    name.b = (Words)D_006D26C0.b;
    self->unk7E4 = 0;
    enemySound_playAt(&self->handle, &name, &pos, 1.0f);
    return 0;
}
