#include "common.h"

/* Inferred from the actor, animation and movement accesses. */
extern const void *PowerLoader_ApproachMoveContinuation_vtable;

struct Handler {
    const void *vt;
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
extern const void *PowerLoader_ApproachAnimContinuation_vtable;

struct Handler2 {
    const void *vt;
};

struct Param {
    u8 pad[0x1C4];
    f32 speed;
    u8 pad1C8[8];
    f32 radius;
    u8 pad1D4[0x24];
    f32 unk1F8, unk1FC, unk200;
    u8 pad204[4];
    f32 turn;
    u8 pad20C[0x10];
    f32 angle;
    u8 pad220[0x38];
    s32 kind;
};
struct Body {
    u8 pad[0x40];
    s128 pos;
};
struct Mover {
    u8 pad[4];
    Body *body;
    u8 pad8[0x3C];
    f32 unk44;
    u8 pad48[0x14];
    s32 mode;
    f32 unk60, speed;
    bool flag, enabled;
    u8 pad6A[0xE];
    Handler *handler;
    u8 pad7C[8];
    u8 steps[4];
};
extern "C" void enemy_Move_begin(Mover *, f32, f32, f32);
struct Name { u128 a, b; };
extern const Name D_006D2DE0, D_006D2E00;
extern "C" s32 enemySound_playAt(s32 *, Name *, s128 *, f32);
extern "C" s32 enemyEffect_playWithMatrix(void *, Name *, void *, s32);
extern "C" void *Puppet_getMatrix(Body *);
extern "C" int zak_pow_Machine_dispatch(void *, int);

struct Self {
    u8 pad[0x1C];
    Param *param;
    Body *body;
    u8 pad24[0x78 - 0x24];
    Table *table;
    u8 pad7C[0x3E0 - 0x7C];
    Mover mover;
    u8 pad468[0x500 - 0x468];
    State state;
    u8 pad52C[8];
    Handler2 *handler;
    u8 pad538[8];
    u8 steps[0x678 - 0x540];
    f32 angle, x, y, z;
    bool flag;
    u8 pad689[0xF];
    void *current;
    bool active;
    u8 pad69D[0xB];
    u8 next[0x30];
    s32 mode;
    u8 pad6DC[0x2FDC - 0x6DC];
    s32 handle;
    u8 effect[4];
};

/* Requests the next sequence step immediately in rider mode, otherwise sets up approach movement, sight, animation,
 * sound and a running effect. */
extern "C" int PowerLoader_enterApproach(Self *self, void *arg)
{
    extern s8 D_00733AE0, D_00733AE8;
    extern Handler D_00733AF0;
    extern Handler2 D_00733AF8;
    if (!D_00733AE0) {
        D_00733AF0.vt = &PowerLoader_ApproachMoveContinuation_vtable;
        D_00733AE0 = 1;
    }
    if (!D_00733AE8) {
        D_00733AF8.vt = &PowerLoader_ApproachAnimContinuation_vtable;
        D_00733AE8 = 1;
    }
    if (self->mode) {
        zak_pow_Machine_dispatch(arg, 10);
        return 0;
    }
    s128 pos;
    Name name;
    s128 *position = &pos;
    pos = self->body->pos;
    name = D_006D2DE0;
    enemySound_playAt(&self->handle, &name, position, 1.0f);
    Param *p = self->param;
    self->current = self->next;
    f32 angle = p->angle * 0.017453291f;
    f32 r = p->radius;
    bool z = p->kind == 0;
    self->x = r;
    self->y = 40.0f;
    self->z = r;
    self->angle = angle;
    self->flag = z;
    self->mover.enabled = true;
    self->mover.body = self->body;
    self->mover.mode = 2;
    self->active = false;
    enemy_Move_begin(&self->mover, p->unk200, p->unk1F8, p->turn * 0.017453291f);
    Param *q = self->param;
    bool active = true;
    /* matching device: keep the two enable stores separate across the call. */
    self->mover.enabled = active;
    self->mover.unk44 = q->unk1FC;
    self->mover.speed = q->speed;
    self->mover.flag = false;
    self->mover.handler = &D_00733AF0;
    enemy_ActionMachine_dispatch(self->mover.steps, 3);
    State *state = &self->state;
    state->item = self->table->get(4);
    state->timer = 0;
    state->flag = 0;
    state->active = 1;
    self->handler = &D_00733AF8;
    enemy_ActionMachine_dispatch(self->steps, 3);
    name = D_006D2E00;
    enemyEffect_playWithMatrix(self->effect, &name, Puppet_getMatrix(self->body), 1);
    return 0;
}
