/* matching device: -mvu0-use-vf1-vf31 for the position arithmetic. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));
/* matching device: the constant vector (0,0,0,1) lives in vf0. */
register Vec unit asm("vf0");

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline bool equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

/* Layouts inferred from the state selection, the motion setup and the tuning fields; shared with func_0017799C. */
struct Name {
    Words lo, hi;
};
struct Table {
    u8 pad[0x38];
    void **entries;
    s32 size;
    void *get(s32 i) const { return i < size ? entries[i] : 0; }
};
struct Body {
    u8 pad[0x10];
    void *state;
    u8 pad14[0x2C];
    s128 position;
};
struct Header {
    u8 pad[0x180];
    Name effect;
    u8 pad1A0[0x1C0 - 0x1A0];
    f32 radius, near, distance;
    u8 pad1CC[4];
    f32 range;
    u8 pad1D4[0x1F8 - 0x1D4];
    f32 boost, limit, speed;
    u8 pad204[4];
    f32 turn;
    u8 pad20C[0x21C - 0x20C];
    f32 angle, rate;
    f32 fastBoost, fastLimit, reach, fastSpeed;
    u8 pad234[4];
    f32 fastTurn;
    u8 pad23C[0x258 - 0x23C];
    s32 fixed;
    /* True when no effect is named. */
    bool plain() const { return equalHalf((s128)effect.lo, 0) && equalHalf((s128)effect.hi, 0); }
};
struct Target { u8 pad[0x30]; Vec position; };
struct Handle { Target *ptr; s32 generation; };
struct Actor {
    u8 pad[0x10];
    Header *header;
    Body *body;
    Table *table;
    u8 pad1C[0x168 - 0x1C];
    Handle enemy;
    u8 pad170[0x1A0 - 0x170];
    s128 point;
};
struct State {
    void *vt;
    Actor *actor;
    u8 data[0x20];
    s32 kind;
    void *item;
    void set(s32 i)
    {
        Actor *owner = actor;
        void **out = &item;
        Table *table = owner->table;
        owner->body->state = data;
        *out = table->get(i);
    }
};
struct Handler { const void *vt; };
struct Guard { s8 done; };
struct Goal {
    void *vt;
    s32 pad04;
    s128 *source;
    f32 radius, height, offset;
    bool active, done;
    u8 pad1A[6];
    s128 position;
};
struct Motion {
    void *vt;
    Body *body;
    u8 pad08[0x18];
    s128 target;
    u8 pad30[4];
    Handler *handler;
    u8 pad38[0xC];
    f32 limit;
    u8 pad48[0x10];
    f32 reach;
    s32 mode;
    f32 elapsed;
    f32 duration;
    bool flag, enabled;
};
struct Sweep {
    f32 angle, rate, limit, radius;
    bool loose;
    f32 phase, delay;
    bool alternate;
    u8 enabled;
    u8 pad1E[6];
    bool done;
};
struct Self {
    u8 pad[8];
    Actor *actor;
    u8 pad0C[0x50 - 0xC];
    Motion motion;
    u8 padC0[0x3B0 - 0xC0];
    State state;
    u8 pad3E0[0x10];
    Goal goal;
    u8 pad420[0x43C - 0x420];
    Handler *handler;
    u8 pad440[0x4B0 - 0x440];
    u8 animation[0x24];
    u8 steps[0x560 - 0x4D4];
    s128 destination;
    u8 pad570[0x10];
    Sweep sweep;
    u8 pad5A8[0x660 - 0x5A8];
    u8 sequence[4];
};

extern "C" {
extern const void *D_006A6738, *D_006A6758, *D_006A6768, *D_006A6A90;
extern s8 D_007320D8, D_007320E8, D_00732108;
extern Guard D_0072C830;
extern Handler D_0072C998, D_007320E0, D_007320F0, D_00732110;
extern u8 D_006354E0, D_006354E9;
extern s32 D_00698E48;
s32 func_004A0F80(void *, s32);
s32 func_0018B5E8(void *, s32);
s32 func_0018BEDC(void *, const Name *, void *, s32);
void *func_00275FF8(Body *);
/* matching device: the definition returns the target as an integer. */
Target *func_0020B468(Handle *);
s128 func_004A1FFC(Self *, const s128 *);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
f32 func_0036F4D4(void *);
void func_0017E988(Motion *, f32, f32, f32);
}

static inline Handler *select(Handler *handler)
{
    if (!D_0072C830.done) {
        D_0072C998.vt = &D_006A6A90;
        D_0072C830.done = 1;
    }
    return handler ? handler : &D_0072C998;
}

static inline Vec Flat(Vec v, f32 y)
{
    s128 xy;
    /* matching device: interleave the scalar with the low word of the vector. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), xy);
}

static inline Vec Normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec F(u128 a) { return (Vec)a; }

struct Vec4 { u128 q; };
struct Matrix {
    Vec4 r[4];
    Matrix();
};

static inline Vec Apply(const Matrix &m, Vec p)
{
    Vec t = p;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), p, 8, t);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f);
    u128 r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    u128 r2 = func_0044BD3C(s, 0.0f, c, 0.0f);
    u128 r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

/* Starts the approach to the point stored in the actor. */
extern "C" s32 func_00176A38(Self *self)
{
    Actor *actor = self->actor;
    Header *data = actor->header;
    if (!data->plain()) {
        void *matrix = func_00275FF8(actor->body);
        func_0018BEDC(self->sequence, &self->actor->header->effect, matrix, 1);
    }
    if (!D_007320D8) {
        D_007320E0.vt = &D_006A6768;
        D_007320D8 = 1;
    }
    Actor *owner = self->actor;
    Header *header = owner->header;
    self->sweep.done = false;
    self->sweep.delay = self->sweep.phase = 0.0f;
    f32 angle = header->angle * 0.0174532905f;
    bool loose = header->fixed == 0;
    f32 radius = header->range;
    self->sweep.loose = loose;
    self->sweep.rate = radius;
    self->sweep.angle = angle;
    self->sweep.radius = radius;
    self->sweep.limit = 40.0f;
    bool alternate = D_006354E9 && !D_006354E0;
    f32 near = header->near;
    self->sweep.alternate = alternate;
    /* matching device: an int value keeps this constant apart from the byte flags below. */
    s32 enabled = 1;
    self->sweep.enabled = enabled;
    self->goal.source = &owner->point;
    self->goal.radius = near;
    self->goal.height = self->goal.offset = 0.0f;
    self->goal.active = false;
    self->goal.done = false;
    Handler *goal = (Handler *)&self->goal;
    Motion *motion = &self->motion;
    self->motion.handler = select(goal);
    self->motion.body = self->actor->body;
    self->motion.enabled = true;
    self->motion.mode = 2;
    Header *next = self->actor->header;
    func_0017E988(motion, next->speed, next->boost, next->turn * 0.0174532905f);
    Header *last = self->actor->header;
    self->motion.flag = false;
    self->handler = &D_007320E0;
    self->motion.limit = last->limit;
    self->motion.duration = last->near;
    self->motion.reach = last->reach;
    func_0018B5E8(self->steps, 3);
    u8 *animation = self->animation;
    func_004A0F80(animation, 5);
    self->state.kind = 17;
    self->state.set(4);
    func_004A0F80(animation, 4);
    return 0;
}

/* Starts the move to a point beyond the actor, straight away from the enemy. */
extern "C" s32 func_00176DF0(Self *self)
{
    if (!D_007320E8) {
        D_007320F0.vt = &D_006A6758;
        D_007320E8 = 1;
    }
    Actor *actor = self->actor;
    Header *data = actor->header;
    if (!data->plain()) {
        void *matrix = func_00275FF8(actor->body);
        func_0018BEDC(self->sequence, &self->actor->header->effect, matrix, 1);
    }
    Actor *now = self->actor;
    s128 pos = now->body->position;
    Target *enemy = func_0020B468(&now->enemy);
    Vec delta = __builtin_mips5900_vsub(15, (Vec)pos, enemy->position, (Vec)pos);
    Vec direction = Normalized(Flat(delta, 0.0f));
    Actor *owner = self->actor;
    Vec offset = __builtin_mips5900_vmulf(15, direction, owner->header->distance, direction);
    Vec to = __builtin_mips5900_vadd(15, (Vec)owner->body->position, offset, offset);
    self->destination = (s128)to;
    self->goal.radius = 0.0f;
    self->goal.height = 0.0f;
    self->goal.active = true;
    self->goal.done = false;
    self->goal.position = (s128)to;
    Handler *goal = (Handler *)&self->goal;
    Motion *motion = &self->motion;
    self->motion.handler = select(goal);
    self->motion.enabled = true;
    self->motion.body = self->actor->body;
    self->motion.mode = 2;
    Header *header = self->actor->header;
    func_0017E988(motion, header->speed, header->boost, header->turn * 0.0174532905f);
    Actor *last = self->actor;
    Vec start = __builtin_mips5900_vadd(15, (Vec)last->body->position, offset, offset);
    self->motion.target = (s128)start;
    self->motion.flag = false;
    self->motion.limit = last->header->limit;
    self->motion.duration = 0.0f;
    self->motion.reach = 1000.0f;
    self->handler = &D_007320F0;
    func_0018B5E8(self->steps, 3);
    u8 *animation = self->animation;
    func_004A0F80(animation, 5);
    self->state.kind = 17;
    self->state.set(9);
    func_004A0F80(animation, 4);
    return 0;
}

/* Starts the move to a random point around the actor. */
extern "C" s32 func_00177624(Self *self)
{
    if (!D_00732108) {
        D_00732110.vt = &D_006A6738;
        D_00732108 = 1;
    }
    Header *header = self->actor->header;
    f32 angle = header->angle * 0.0174532905f;
    bool loose = header->fixed == 0;
    f32 radius = header->radius;
    self->sweep.loose = loose;
    self->sweep.rate = header->rate;
    self->sweep.angle = angle;
    self->sweep.done = false;
    self->sweep.limit = 40.0f;
    self->sweep.radius = radius;
    u128 ahead = m2c_ee_vec4_bits(0.0f, 0.0f, header->reach, 1.0f);
    f32 turn = func_0036F4D4(&D_00698E48) * 6.2831855f;
    Matrix m = RotY(turn);
    s128 point = (s128)__builtin_mips5900_vadd(15, (Vec)self->actor->body->position, Apply(m, F(ahead)),
                                                     (Vec)self->actor->body->position);
    s128 target = func_004A1FFC(self, &point);
    self->goal.position = target;
    self->goal.radius = 0.0f;
    self->goal.active = true;
    self->goal.done = false;
    self->goal.height = 0.0f;
    Handler *goal = (Handler *)&self->goal;
    Motion *motion = &self->motion;
    self->motion.handler = select(goal);
    self->motion.enabled = true;
    self->motion.body = self->actor->body;
    self->motion.mode = 2;
    header = self->actor->header;
    func_0017E988(motion, header->fastSpeed, header->fastBoost, header->fastTurn * 0.0174532905f);
    header = self->actor->header;
    self->motion.target = target;
    self->motion.flag = true;
    self->motion.limit = header->fastLimit;
    self->motion.duration = 0.0f;
    self->handler = &D_00732110;
    self->motion.reach = header->reach;
    func_0018B5E8(self->steps, 3);
    u8 *animation = self->animation;
    func_004A0F80(animation, 5);
    self->state.kind = 0;
    State *state = &self->state;
    self->state.set(3);
    if (!state->item)
        self->state.set(2);
    func_004A0F80(animation, 4);
    /* matching device: self stays live to the end, which keeps the item pointer of the first selection out of a0. */
    asm("" : : "r"(self));
    return 0;
}
