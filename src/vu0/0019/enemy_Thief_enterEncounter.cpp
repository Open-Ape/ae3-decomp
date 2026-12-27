/* matching device: -mvu0-use-vf1-vf31 keeps the position and direction in the VU. */
#include "common.h"
#include "m2c_ee_packed.h"

/* Inferred from the actor, animation and movement accesses. */
extern const void *enemy_Thief_EncounterMoveContinuation_vtable;
extern s8 D_00732E90;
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

extern Handler D_00732E98;
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: use the VU constant's W lane for the reciprocal length. */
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
    u8 pad60[0x68];
    f32 angle;
};
struct Mover {
    u8 pad[0x5C];
    s32 mode;
    f32 time, duration;
    bool flag, enabled;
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
    u8 pad[0x2C];
    Body *body;
    u8 pad30[0xA0 - 0x30];
    Table *table;
    u8 padA4[0x420 - 0xA4];
    Mover h;
    Vertical v;
    u8 pad4E8[0x598 - 0x4E8];
    State state;
    u8 pad5C4[8];
    Handler *handler;
    u8 pad5D0[8];
    u8 steps[0x6F4 - 0x5D8];
    void *source;
    s128 hit;
    u8 pad710[0x3C];
    f32 distance;
};

extern "C" void enemy_Move_begin(Mover *, f32, f32, f32);
extern "C" void enemy_Jump_begin(Vertical *, int, f32, f32, f32, f32);
extern "C" s128 thief_findGroundWithin(const v4sf *, f32);
extern "C" s128 entity_getNearestTargetPoint(void *, s128);
struct Key { u128 q; };
extern "C" void Puppet_turnTo(Body *, Key);

/* Jumps forward by the configured entry distance, starts the encounter motion and turns toward the player. */
extern "C" s32 enemy_Thief_enterEncounter(Self *p)
{
    if (!D_00732E90) {
        D_00732E98.vt = &enemy_Thief_EncounterMoveContinuation_vtable;
        D_00732E90 = 1;
    }
    Body *body = p->body;
    v4sf dir = normalized(body->dir);
    v4sf scaled = __builtin_mips5900_vmulf(15, dir, p->distance, dir);
    v4sf probe = __builtin_mips5900_vadd(15, body->pos, scaled, body->pos);
    s128 hit = thief_findGroundWithin(&probe, 100.0f);
    /* matching device: load gravity before height in the last float argument. */
    register f32 gravity asm("$f15") = 196.0f;
    p->hit = hit;
    s128 position = (s128)p->body->pos;
    enemy_Jump_begin(&p->v, 0, GetY(position), GetY(hit), 20.0f, gravity);
    f32 duration = p->v.duration;
    f32 speed = p->distance / duration;
    p->v.handler = 0;
    enemy_ActionMachine_dispatch(p->v.steps, 3);
    p->h.enabled = true;
    p->h.mode = 2;
    enemy_Move_begin(&p->h, speed, 0.0f, 0.0f);
    p->h.time = 0.0f;
    p->h.progress = 0.0f;
    p->h.duration = duration;
    p->h.handler = &D_00732E98;
    p->h.flag = false;
    enemy_ActionMachine_dispatch(p->h.steps, 3);
    State *state = &p->state;
    state->item = p->table->get(5);
    state->active = true;
    state->flag = false;
    state->timer = 0;
    p->handler = 0;
    enemy_ActionMachine_dispatch(p->steps, 3);
    p->body->angle = 6.28318548f;
    v4sf target = (v4sf)entity_getNearestTargetPoint(p->source, (s128)p->body->pos);
    v4sf diff = __builtin_mips5900_vsub(15, target, p->body->pos, target);
    Key key = { (u128)diff };
    Puppet_turnTo(p->body, key);
    return 0;
}
