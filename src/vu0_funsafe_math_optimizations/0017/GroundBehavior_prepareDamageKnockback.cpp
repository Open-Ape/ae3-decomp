/* matching device: -mvu0-use-vf1-vf31 for the position arithmetic; -funsafe-math-optimizations selects the
   single rsqrt.s for distance over square root. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: the constant vector (0,0,0,1) lives in vf0. */
register Vec unit asm("vf0");

/* Layouts inferred from the step handlers, the motion setup and the position updates. */
struct Walker;
struct Table {
    u8 pad[0x38];
    void **entries;
    s32 count;
    void *get(s32 i) const { return i < count ? entries[i] : 0; }
};
struct Body {
    u8 pad[0x10];
    void *state;
    u8 pad14[0x2C];
    s128 position;
};
struct Header { u8 pad[0x38]; f32 gravity; };
struct Actor {
    u8 pad[0xC];
    Header *header;
    u8 pad10[4];
    Body *body;
    Table *table;
    u8 pad1C[0x4C - 0x1C];
    Walker *walker;
    u8 pad50[0x88 - 0x50];
    f32 height;
};
struct State {
    void *vt;
    Body *body;
    u8 data[0x18];
    void *item;
    s32 timer;
    bool flag, pad29, active;
    void set(void *value)
    {
        item = value;
        timer = 0;
        flag = false;
        active = true;
    }
};
struct Handler { const void *vt; };
struct Motion { void *vt; Body *body; u8 pad[0x18]; };
struct Vertical { void *vt; Body *body; u8 pad08[0x14]; f32 duration; };
struct Self {
    u8 pad[8];
    Actor *actor;
    u8 pad0C[0x14];
    State current;
    u8 pad4C[0xC0 - 0x4C];
    Vertical vertical;
    u8 padE0[0x180 - 0xE0];
    Motion turn, slide;
    u8 pad1C0[0x42C - 0x1C0];
    Handler *handler;
    u8 pad430[0x46C - 0x430];
    Handler *slideHandler;
    u8 pad470[0x4C8 - 0x470];
    s32 primary[6], last[6], first[3], second[3];
    u8 pad510[0x5D8 - 0x510];
    void *ctx;
    s32 elapsed;
    Vec start; s128 target; Vec position;
    f32 progress, speed;
    bool done, paused, failed;
    u8 pad61B[5];
    s32 travel[3];
    const Vec *direction;
};

extern "C" {
extern const f32 game_pictureTime;
extern s8 D_00732150;
extern Handler D_00732158;
extern const void *GroundContinuation_KnockbackAfterVibration_vtable;
s32 enemy_ActionMachine_dispatch(void *, s32);
void enemy_Flash_begin(Motion *, f32);
void enemy_Vibration_begin(Motion *, s32, f32);
s128 NavWalker_limit(Walker *, s128);
s128 GroundBehavior_findGroundWithin(Self *, Vec *, f32);
void enemy_Jump_begin(Vertical *, s32, f32, f32, f32, f32);
f32 Vector_dot(s128, s128);
}

static inline f32 X(Vec v)
{
    f32 f;
    /* matching device: extract the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 Y(s128 v)
{
    return X((Vec)m2c_ee_prot3w(v));
}

static inline Vec Flat(Vec v, f32 y)
{
    s128 xy;
    /* matching device: interleave the scalar with the low word of the vector. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), xy);
}

static inline s128 setY(s128 v, f32 y)
{
    s128 xy;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline s128 pack(f32 x, f32 y)
{
    s128 r;
    /* matching device: pack two scalar words directly. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline Vec Dot(Vec a, Vec b)
{
    Vec sum = __builtin_mips5900_vmul(15, a, b, a);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    return __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
}

/* Starts the hit animation, flash and vibration, and prepares a short displacement in the hit direction before
 * knockback. */
extern "C" s32 GroundBehavior_prepareDamageKnockback(Self *self, void *ctx)
{
    if (!D_00732150) {
        D_00732158.vt = &GroundContinuation_KnockbackAfterVibration_vtable;
        D_00732150 = 1;
    }
    enemy_ActionMachine_dispatch(self->first, 1);
    self->turn.body = self->actor->body;
    enemy_Flash_begin(&self->turn, 0.75f);
    enemy_ActionMachine_dispatch(self->first, 3);
    enemy_ActionMachine_dispatch(self->second, 1);
    self->slide.body = self->actor->body;
    enemy_Vibration_begin(&self->slide, 0, 0.08f);
    self->slideHandler = &D_00732158;
    enemy_ActionMachine_dispatch(self->second, 3);
    Actor *a = self->actor;
    Table *table = a->table;
    a->body->state = self->current.data;
    self->current.body = a->body;
    self->current.set(table->get(11));
    self->handler = 0;
    enemy_ActionMachine_dispatch(self->primary, 3);
    /* matching device: one zero is shared by the packed lanes and the progress field. */
    f32 zero = 0.0f;
    Actor *actor = self->actor;
    Vec base = (Vec)actor->body->position;
    Vec look = Flat(*self->direction, zero);
    /* matching device: the squared length and then the unit vector stay in vf3. */
    register Vec dir asm("vf3") = Dot(look, look);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, dir, 1));
    dir = __builtin_mips5900_vmulf(15, look, inv, dir);
    /* matching device: the scaled step takes vf1 instead of reusing vf3. */
    register Vec move asm("vf1") = __builtin_mips5900_vmulf(15, dir, 15.0f, dir);
    s128 end = (s128)__builtin_mips5900_vadd(15, base, move, move);
    s128 found = NavWalker_limit(actor->walker, end);
    Vec level = (Vec)setY(found, Y(end));
    Vec delta = __builtin_mips5900_vsub(15, level, (Vec)self->actor->body->position, level);
    s128 shift = m2c_ee_ppacw(pack(zero, zero), pack(zero, self->actor->height));
    Vec diff = __builtin_mips5900_vsub(15, level, (Vec)shift, level);
    Vec flat = Flat(delta, zero);
    f32 length = X(Dot(flat, flat));
    s128 moved = GroundBehavior_findGroundWithin(self, &diff, 30.0f);
    length = __builtin_sqrtf(length);
    s128 target = (s128)__builtin_mips5900_vadd(15, (Vec)moved, (Vec)shift, (Vec)shift);
    s128 kept = target;
    enemy_ActionMachine_dispatch(self->last, 1);
    f32 y = Y(target);
    self->vertical.body = self->actor->body;
    enemy_Jump_begin(&self->vertical, 0, Y((s128)self->actor->body->position), y, 9.0f, self->actor->header->gravity * 98.0f);
    f32 speed = length / self->vertical.duration;
    enemy_ActionMachine_dispatch(self->travel, 1);
    speed *= game_pictureTime;
    self->ctx = ctx;
    Vec from = (Vec)self->actor->body->position;
    self->progress = zero;
    self->target = kept;
    self->start = from;
    self->position = from;
    self->elapsed = 0;
    Vec path = __builtin_mips5900_vsub(15, (Vec)target, from, (Vec)target);
    self->speed = speed / __builtin_sqrtf(Vector_dot((s128)path, (s128)path));
    self->done = false;
    self->paused = false;
    self->failed = false;
    return 0;
}
