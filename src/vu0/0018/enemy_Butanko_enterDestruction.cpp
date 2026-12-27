/* matching device: -mvu0-use-vf1-vf31 keeps the position and direction in the VU. */
#include "common.h"
#include "m2c_ee_packed.h"

/* Inferred from the actor, animation and movement accesses. */
extern const void *enemy_Butanko_DestructionJumpContinuation_vtable;
extern s8 D_00732C00;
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

extern Handler D_00732C08;
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: use the VU constant's W lane for the reciprocal length. */
register v4sf vz asm("vf0");
static inline v4sf normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, v);
    return d;
}

static inline f32 GetY(s128 v)
{
    f32 f;
    /* matching device: read the rotated vector's low word. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(m2c_ee_prot3w(v)));
    return f;
}
struct Body {
    u8 pad[0x40];
    v4sf pos, dir;
    u8 pad60[0x41];
    bool flag;
};
struct Mover {
    u8 pad[0x5C];
    s32 mode;
    f32 time, duration;
    bool flag, enabled, extra;
    f32 progress;
    u8 pad70[8];
    Handler *handler;
    u8 pad7C[8];
    u8 steps[0xC];
};
struct Vertical {
    u8 pad[0x1C];
    f32 duration;
    u8 pad20[0x10];
    Handler *handler;
    u8 steps[4];
};
struct Self {
    u8 pad[0x20];
    Body *body;
    u8 pad24[0x90 - 0x24];
    Table *table;
    u8 pad94[0x330 - 0x94];
    union { v4sf dir; s128 bits; } axis;
    u8 pad340[0x110];
    Mover h;
    Vertical v;
    u8 pad518[8];
    u8 turn[0x70];
    v4sf side;
    u8 pad5A0[0x1C];
    u8 sideSteps[0xC];
    State state;
    u8 pad5F4[8];
    Handler *handler;
    u8 pad600[8];
    u8 steps[0x780 - 0x608];
    s128 hit;
    u8 pad790[0x18];
    s32 mode;
    u8 pad7AC[0xD70 - 0x7AC];
    s128 first, second;
};

extern "C" void enemy_Move_begin(Mover *, f32, f32, f32);
extern "C" void enemy_Jump_begin(Vertical *, int, f32, f32, f32, f32);
extern "C" s128 butanko_findGroundWithin(const v4sf *, f32);
extern "C" void enemy_Spin_begin(void *, s32, u8, f32, f32);

static inline s128 flat(s128 v, f32 zero)
{
    s128 xy;
    /* matching device: replace the Y word before normalizing. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(zero), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}
/* Starts the destruction animation and, in mode 2, launches Butanko into a spinning jump toward a point 100 units away. */
extern "C" s32 enemy_Butanko_enterDestruction(Self *p)
{
    if (!D_00732C00) {
        D_00732C08.vt = &enemy_Butanko_DestructionJumpContinuation_vtable;
        D_00732C00 = 1;
    }
    State *state = &p->state;
    state->item = p->table->get(11);
    state->timer = 0;
    state->flag = false;
    state->active = true;
    p->handler = 0;
    enemy_ActionMachine_dispatch(p->steps, 3);
    if (p->mode == 2) {
        f32 zero = 0.0f;
        v4sf dir = normalized((v4sf)flat(p->axis.bits, zero));

        f32 distance = 100.0f;
        v4sf scaled = __builtin_mips5900_vmulf(15, dir, distance, dir);
        v4sf probe = __builtin_mips5900_vadd(15, p->body->pos, scaled, p->body->pos);
        s128 hit = butanko_findGroundWithin(&probe, 10.0f);
        /* matching device: separate the height and gravity loads. */
        register f32 gravity asm("$f15") = 196.0f;
        p->hit = hit;
        s128 position = (s128)p->body->pos;
        enemy_Jump_begin(&p->v, 0, GetY(position), GetY(hit), 20.0f, gravity);
        f32 duration = p->v.duration;
        f32 speed = distance / duration;
        p->v.handler = &D_00732C08;
        enemy_ActionMachine_dispatch(p->v.steps, 3);
        p->h.enabled = true;
        p->h.mode = 2;
        enemy_Move_begin(&p->h, speed, zero, zero);
        p->h.time = zero;
        p->h.progress = zero;
        p->h.duration = duration;
        p->h.flag = false;
        p->h.extra = false;
        p->h.handler = 0;
        enemy_ActionMachine_dispatch(p->h.steps, 3);
        p->body->flag = false;
        enemy_Spin_begin(p->turn, 1, 1, zero, -15.707963f);
        /* matching device: assign XZW and Y separately, overwriting every lane. */
        register v4sf up asm("vf2");
        /* matching device: reserve the destination for both masked writes. */
        asm("" : "=j"(up));
        up = __builtin_mips5900_vsub(13, vz, vz, up);
        up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
        v4sf axis = p->axis.dir;
        v4sf cross = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(axis, up), up, axis);
        v4sf d = __builtin_mips5900_vmul(15, cross, cross, cross);
        d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
        d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
        v4sf side = __builtin_mips5900_vmulf(15, cross, inv, cross);
        p->side = side;
        enemy_ActionMachine_dispatch(p->sideSteps, 3);
        s128 pos = (s128)p->body->pos;
        s128 high = m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, pos));
        p->second = p->first = m2c_ee_pcpyld(high, pos);
    }
    return 0;
}
