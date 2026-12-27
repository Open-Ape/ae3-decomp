/* matching device: -mvu0-use-vf1-vf31 keeps the position and direction in the VU. */
#include "common.h"

/* Inferred from the actor, animation and movement accesses. */
extern const void *enemy_Butanko_EscapeMoveContinuation_vtable;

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
extern const void *enemy_Butanko_EscapeAnimContinuation_vtable;

struct Handler2 {
    const void *vt;
};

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
struct Target {
    u8 pad[0x30];
    v4sf pos;
};
extern "C" Target *Puppet_getMatrix(Body *);
/* matching device: vf0 supplies one in W for the reciprocal square root. */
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

extern "C" s128 enemy_Butanko_getPlayerPoint(void *);
typedef long Half __attribute__((mode(V2DI)));
static inline v4sf flat(s128 value)
{
    Words bits = (Words)value;
    /* matching device: the zero for the interleave stays in t6. */
    register s32 zero asm("t6") = 0;
    Words xy;
    /* matching device: zero Y and keep X in the low pair. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(zero), "r"(bits));
    Half zw = __builtin_mips5900_pcpyud((Half)bits, (Half)bits);
    return (v4sf)(u128)__builtin_mips5900_pcpyld(zw, (Half)xy);
}
extern "C" Words butanko_findGround(const v4sf *);

struct Self {
    u8 pad[0x1C];
    Param *param;
    Body *body;
    u8 padBody[0x90 - 0x24];
    Table *table;
    u8 padTable[0x450 - 0x94];
    Mover mover;
    u8 padMover[0x5C8 - 0x4D8];
    State state;
    u8 padState[8];
    Handler2 *handler;
    u8 padHandler[8];
    u8 steps[0x780 - 0x608];
    u128 hit;
};

/* The difference is an s128 value, so the result can share the register of the call result. */
static inline s128 vsub(s128 a, s128 b)
{
    v4sf x = (v4sf)a, y = (v4sf)b;
    return (s128)__builtin_mips5900_vsub(15, x, y, x);
}

/* Starts escape movement toward a ground point away from the player and requests the running animation. */
extern "C" int enemy_Butanko_enterEscape(Self *p)
{
    extern s8 D_00732BD0, D_00732BD8;
    extern Handler D_00732BE0;
    extern Handler2 D_00732BE8;
    if (!D_00732BD0) {
        /* matching device: write the guard before assigning the table. */
        *(volatile s8 *)&D_00732BD0 = 1;
        D_00732BE0.vt = &enemy_Butanko_EscapeMoveContinuation_vtable;
    }
    if (!D_00732BD8) {
        /* matching device: write the guard before assigning the table. */
        *(volatile s8 *)&D_00732BD8 = 1;
        D_00732BE8.vt = &enemy_Butanko_EscapeAnimContinuation_vtable;
    }
    s128 from = (s128)Puppet_getMatrix(p->body)->pos;
    s128 diff = vsub(from, enemy_Butanko_getPlayerPoint(p));
    v4sf dir = normalized(flat(diff));
    v4sf origin = Puppet_getMatrix(p->body)->pos;
    v4sf delta = __builtin_mips5900_vmulf(15, dir, p->param->distance, dir);
    v4sf target = __builtin_mips5900_vadd(15, origin, delta, origin);
    Words hit = butanko_findGround(&target);
    p->hit = (u128)hit;
    Body *body = p->body;
    Param *q = p->param;
    p->mover.body = body;
    f32 angle = q->angleDegrees * 0.01745329052f;
    p->mover.enabled = true;
    p->mover.mode = 2;
    enemy_Move_begin(&p->mover, q->unk200, q->unk1F8, angle);
    p->mover.speed = 3.0f;
    p->mover.flag = false;
    p->mover.handler = &D_00732BE0;
    enemy_ActionMachine_dispatch(p->mover.steps, 3);
    State *state = &p->state;
    state->item = p->table->get(4);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    p->handler = &D_00732BE8;
    enemy_ActionMachine_dispatch(p->steps, 3);
    return 0;
}
