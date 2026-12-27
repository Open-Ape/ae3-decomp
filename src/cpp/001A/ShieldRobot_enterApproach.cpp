#include "common.h"

extern const void *ShieldRobot_ApproachMoveContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&ShieldRobot_ApproachMoveContinuation_vtable) {}
};

struct Table {
    u8 pad[0x38];
    s32 *entries;
    int count;
    s32 get(int i) const { return i < count ? entries[i] : 0; }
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

struct Name { u128 a, b; };
struct Body {
    u8 pad[0x40];
    s128 pos;
};

extern const Name D_006D3430;
extern "C" s32 enemySound_playAt(s32 *, Name *, s128 *, f32);

struct Self {
    u8 pad0[0xC];
    Param *param;
    Body *body;
    u8 pad14[0x5C];
    Table *table;
    u8 pad74[0x36C];
    Mover mover;
    u8 pad468[0x1EC];
    f32 angle;
    f32 x;
    f32 y;
    f32 z;
    bool flag;
    u8 pad665[0xF];
    void *current;
    bool active;
    u8 pad679[0xB];
    u8 steps[1];
    u8 pad685[0x33];
    s32 unk6B8;
    s32 unk6BC;
    u8 pad6C0[0xC];
    s32 unk6CC;
    u8 pad6D0[0x600];
    s32 handle;
};

extern "C" void enemy_Move_begin(Mover *, f32, f32, f32);
extern "C" void Puppet_play(void *, s32, u32, s32);

/* Sets up the robot's approach movement, range sensor, movement sound and motion 3, resetting its near and far timers. */
extern "C" int ShieldRobot_enterApproach(Self *self)
{
    static Handler handler;
    s128 pos = self->body->pos;
    Name name = D_006D3430;
    enemySound_playAt(&self->handle, &name, &pos, 1.0f);
    Param *p = self->param;
    self->current = self->steps;
    f32 ang = p->unk21C * 0.017453291f;
    f32 r = p->unk1D0;
    bool z = p->unk258 == 0;
    self->x = r;
    self->y = 40.0f;
    self->z = r;
    self->angle = ang;
    self->flag = z;
    self->mover.b69 = 1;
    self->mover.body = self->body;
    self->mover.mode = 2;
    self->active = 0;
    enemy_Move_begin(&self->mover, p->unk200, p->unk1F8, p->unk208 * 0.017453291f);
    self->mover.speed = 0.0f;
    self->mover.b68 = 0;
    self->mover.handler = &handler;
    enemy_ActionMachine_dispatch(self->mover.steps, 3);
    Puppet_play(self->body, self->table->get(3), 0, 0);
    self->unk6B8 = 0;
    self->unk6BC = 0;
    self->unk6CC = 0;
    return 0;
}
