/* matching device: -mvu0-use-vf1-vf31 keeps the position and direction in the VU. */
#include "common.h"

/* Inferred from the actor, animation and movement accesses. */
extern const void *PowerLoader_EscapeMoveContinuation_vtable;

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
extern const void *PowerLoader_EscapeAnimContinuation_vtable;

struct Handler2 {
    const void *vt;
};

typedef float v4sf __attribute__((vector_size(16)));
typedef s128 Words;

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
struct Name { u128 a, b; };
extern "C" s32 enemyEffect_playWithMatrix(void *, Name *, void *, s32);
extern const Name D_006D2E40;
/* matching device: VU zero register */
register v4sf vz asm("vf0");

static inline v4sf normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

extern "C" s128 PowerLoader_getPlayerPoint(void *);
extern "C" Words powerLoader_findGroundWithin(const v4sf *, s32, f32);

struct Self {
    u8 pad[0x1C];
    Param *param;
    Body *body;
    u8 padBody[0x78 - 0x24];
    Table *table;
    u8 padTable[0x3BC - 0x7C];
    bool flag;
    u8 padFlag[0x3E0 - 0x3BD];
    Mover mover;
    u8 padMover[0x500 - 0x468];
    State state;
    u8 padState[8];
    Handler2 *handler;
    u8 padHandler[8];
    u8 steps[0x6C0 - 0x540];
    Words hit;
    u8 padHit[0x2FE0 - 0x6D0];
    u8 effect[4];
};

/* Uses the direction away from the player to set a vertically probed target and starts the escape move, animation and
 * running effect. */
extern "C" int PowerLoader_enterEscape(Self *p)
{
    extern s8 D_00733B20, D_00733B28;
    extern Handler D_00733B30;
    extern Handler2 D_00733B38;
    if (!D_00733B20) {
        D_00733B30.vt = &PowerLoader_EscapeMoveContinuation_vtable;
        D_00733B20 = 1;
    }
    if (!D_00733B28) {
        D_00733B38.vt = &PowerLoader_EscapeAnimContinuation_vtable;
        D_00733B28 = 1;
    }
    Name name;
    v4sf start = (v4sf)PowerLoader_getPlayerPoint(p);
    p->hit = (Words)start;
    v4sf dir = normalized(__builtin_mips5900_vsub(15, p->body->pos, start, start));
    v4sf target = __builtin_mips5900_vmulf(15, dir, p->param->distance, dir);
    Words hit = powerLoader_findGroundWithin(&target, 0, 10.0f);
    Body *body = p->body;
    p->hit = hit;
    p->mover.body = body;
    p->mover.enabled = true;
    p->mover.mode = 2;
    Param *q = p->param;
    f32 angle = q->angleDegrees * 0.01745329052f;
    enemy_Move_begin(&p->mover, q->unk200, q->unk1F8, angle);

    p->mover.unk44 = p->param->unk1FC;
    p->mover.speed = 3.0f;
    bool active = true;
    p->mover.enabled = active;
    p->mover.flag = false;
    p->mover.handler = &D_00733B30;
    enemy_ActionMachine_dispatch(p->mover.steps, 3);
    State *state = &p->state;
    state->item = p->table->get(4);
    state->timer = 0;
    state->flag = 0;
    state->active = 1;
    p->handler = &D_00733B38;
    enemy_ActionMachine_dispatch(p->steps, 3);
    p->flag = false;
    name = D_006D2E40;
    /* matching device: finish copying the name before fetching the transform. */
    asm volatile("" ::: "memory");
    enemyEffect_playWithMatrix(p->effect, &name, Puppet_getMatrix(p->body), 1);
    return 0;
}
