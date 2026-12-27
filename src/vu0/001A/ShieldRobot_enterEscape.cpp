/* matching device: -mvu0-use-vf1-vf31 keeps the position and direction in the VU. */
#include "common.h"

/* Field names and call signatures are inferred from the movement and table lookups. */
extern const void *ShieldRobot_EscapeMoveContinuation_vtable, *ShieldRobot_EscapeAnimContinuation_vtable;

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

typedef float v4sf __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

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
extern "C" Words shieldRobot_findGround(const v4sf *);

struct Self {
    u8 pad[0xC];
    Param *param;
    Body *body;
    u8 pad14[0x70 - 0x14];
    Table *table;
    u8 pad74[0x3BC - 0x74];
    bool flag;
    u8 pad3BD[0x3E0 - 0x3BD];
    Mover mover;
    u8 pad468[0x500 - 0x468];
    State state;
    u8 pad52C[8];
    Handler *handler;
    u8 pad538[8];
    u8 steps[0x6A0 - 0x540];
    Words hit;
    u8 pad6B0[0x6CC - 0x6B0];
    s32 mode;
};

/* Sets a vertically probed destination behind the robot and requests escape movement and motion 4. */
extern "C" int ShieldRobot_enterEscape(Self *p)
{
    extern s8 D_00734040, D_00734048;
    extern Handler D_00734050;
    extern Handler D_00734058;
    if (!D_00734040) {
        /* matching device: write the guard before assigning the table. */
        *(volatile s8 *)&D_00734040 = 1;
        D_00734050.vt = &ShieldRobot_EscapeMoveContinuation_vtable;
    }
    if (!D_00734048) {
        /* matching device: write the guard before assigning the table. */
        *(volatile s8 *)&D_00734048 = 1;
        D_00734058.vt = &ShieldRobot_EscapeAnimContinuation_vtable;
    }
    v4sf origin = p->body->pos;
    v4sf delta = __builtin_mips5900_vmulf(15, p->body->dir, p->param->distance, origin);
    v4sf target = __builtin_mips5900_vsub(15, origin, delta, origin);
    Words hit = shieldRobot_findGround(&target);
    Body *body = p->body;
    /* matching device: keep the parameter block in t6. */
    register Param *q asm("t6") = p->param;
    p->mover.body = body;
    f32 angle = q->angleDegrees * 0.01745329052f;
    p->mover.enabled = true;
    p->mover.mode = 2;
    /* matching device: keep the hit vector live through the parameter load. */
    asm("" : "+r"(hit) : "r"(q));
    p->hit = hit;
    enemy_Move_begin(&p->mover, q->unk200, q->unk1F8, angle);
    p->mover.speed = 0.0f;
    p->mover.flag = false;
    p->mover.handler = &D_00734050;
    enemy_ActionMachine_dispatch(p->mover.steps, 3);
    State *state = &p->state;
    state->item = p->table->get(4);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    p->handler = &D_00734058;
    enemy_ActionMachine_dispatch(p->steps, 3);
    p->flag = false;
    p->mode = 0;
    return 0;
}
