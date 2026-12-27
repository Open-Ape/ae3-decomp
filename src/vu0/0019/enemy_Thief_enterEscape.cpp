/* Start of a move: plays a sound at the body, aims the mover at the point behind it and sets up the item state and
   the effect. Layout inferred from the actor, animation and movement accesses. */
#include "common.h"

extern const void *enemy_Thief_EscapeMoveContinuation_vtable;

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
extern const void *enemy_Thief_EscapeAnimContinuation_vtable;

struct Handler2 {
    const void *vt;
};

typedef float v4sf __attribute__((vector_size(16)));

struct Param {
    u8 pad[0x1C8];
    f32 distance;
    u8 pad1CC[0x2C];
    f32 unk1F8;
    f32 unk1FC;
    f32 unk200;
    u8 pad204[4];
    f32 angleDegrees;
};
struct Body {
    u8 pad[0x40];
    v4sf pos, dir;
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
struct Target {
    u8 pad[0x30];
    v4sf pos;
};
extern "C" Target *Puppet_getMatrix(Body *);
struct Name { s128 lo, hi; };
extern "C" s32 enemyEffect_playWithMatrix(void *, Name *, void *, s32);
extern Name D_006D19A0;
extern Name D_006D1980;
extern "C" s32 enemySound_playAt(void *, Name *, const s128 *, f32);
extern "C" s128 thief_findGround(const v4sf *);

struct Self {
    u8 pad[0x28];
    Param *param;
    Body *body;
    u8 padBody[0xA0 - 0x30];
    Table *table;
    u8 padTable[0x3FC - 0xA4];
    bool flag;
    u8 padFlag[0x420 - 0x3FD];
    Mover mover;
    u8 padMover[0x598 - 0x4A8];
    State state;
    u8 padState[8];
    Handler2 *handler;
    u8 padHandler[8];
    u8 steps[0x700 - 0x5D8];
    s128 hit;
    u8 padHit[0x900 - 0x710];
    s32 handle;
    u8 effect[4];
};

extern "C" int enemy_Thief_enterEscape(Self *p)
{
    extern s8 D_00732ED0, D_00732ED8;
    extern Handler D_00732EE0;
    extern Handler2 D_00732EE8;
    if (!D_00732ED0) {
        D_00732EE0.vt = &enemy_Thief_EscapeMoveContinuation_vtable;
        D_00732ED0 = 1;
    }
    if (!D_00732ED8) {
        D_00732EE8.vt = &enemy_Thief_EscapeAnimContinuation_vtable;
        D_00732ED8 = 1;
    }
    s128 pos = (s128)p->body->pos;
    const s128 *position = &pos;
    Name name;
    name = D_006D1980;
    enemySound_playAt(&p->handle, &name, position, 1.0f);
    v4sf origin = p->body->pos;
    v4sf delta = __builtin_mips5900_vmulf(15, p->body->dir, p->param->distance, origin);
    v4sf target = __builtin_mips5900_vsub(15, origin, delta, origin);
    s128 hit = thief_findGround(&target);
    Body *body = p->body;
    Param *q = p->param;
    p->hit = hit;
    p->mover.body = body;
    f32 angle = q->angleDegrees * 0.01745329052f;
    p->mover.enabled = true;
    p->mover.mode = 2;
    enemy_Move_begin(&p->mover, q->unk200, q->unk1F8, angle);
    p->mover.speed = 3.0f;
    p->mover.flag = false;
    p->mover.handler = &D_00732EE0;
    enemy_ActionMachine_dispatch(p->mover.steps, 3);
    State *state = &p->state;
    state->item = p->table->get(4);
    state->timer = 0;
    state->flag = 0;
    state->active = 1;
    p->handler = &D_00732EE8;
    enemy_ActionMachine_dispatch(p->steps, 3);
    name = D_006D19A0;
    enemyEffect_playWithMatrix(p->effect, &name, Puppet_getMatrix(p->body), 1);
    p->flag = false;
    return 0;
}
