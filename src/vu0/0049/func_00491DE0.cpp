#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the matrix and motion operations. */
typedef float Vec __attribute__((vector_size(16)));

struct Vec4;
extern "C" s128 func_0044BD80(s128, s32, f32);

/* The pointer never changes, so each reference keeps its own stack slot. */
struct ElemRef {
    Vec4 *const p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32 v) const;
};

struct Vec4 {
    s128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    s128 t;
    /* matching device: preserve the shift latency before extracting the selected lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: move the low word into a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void ElemRef::operator=(f32 v) const
{
    p->q = func_0044BD80(p->q, i, v);
}

struct Matrix { s128 row[4]; };
struct Motion { f32 y, end, duration, start, height, speed; };
struct Effect {
    s128 direction, position;
    f32 strength;
    s128 kind;
    s64 serial;
    Effect(f32 s, s128 d, s128 p, s128 k, s64 n) : direction(d), position(p), strength(s), kind(k), serial(n) {}
};

/* Inferred from the state dispatch, motion update and effect arguments. */
struct Actor {
    struct Methods {
        void *gap[11];
        Matrix (*transform)(Actor *);
    } *vt;
    u8 gap04[0x5C];
    s32 state;
    u8 gap64[8];
    f32 delay;
    u8 gap70[4];
    s32 pending;
    u8 blocked, gap79[2], active;
    u8 gap7C[0x64];
    void *model;
    u8 gapE4[12];
    Vec4 position;
    s128 direction;
    u8 gap110[16];
    f32 delta;
    u8 gap124[0x28];
    f32 elapsed;
    u8 gap150[0x18];
    f32 height, duration, start;
    u8 gap174[0x34];
    f32 limit;
    u8 gap1AC[0x2674 - 0x1AC];
    f32 current;
    u8 gap2678[4];
    f32 maximum;
    u8 gap2680[0x32D0 - 0x2680];
    Vec4 velocity;
    f32 fall, remaining;
};

extern "C" {
void func_001043E8(Actor *, s32, s32);
void func_00104470(Actor *, s32);
s32 func_001058B4(s32);
void func_00105E98(Motion *, s32);
s32 func_00106610(s32, s32, f32);
s32 func_00106668(s128, s128, s32);
s128 func_00108830(void);
void func_00108C44(void *, s128, Actor *, Effect, f32);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010D080(void *, s128);
void func_0010EFE0(void *, const char *);
s128 func_00495A60(Actor *);
s128 func_004960F4(Actor *);
extern s64 D_006A2F28;
extern const char D_006C3250[], D_006C3270[];
extern s128 D_006C3990;
}

static inline s128 Add(s128 a, s128 b) { return (s128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 Sub(s128 a, s128 b) { return (s128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 Scale(s128 v, f32 k) { return (s128)__builtin_mips5900_vmulf(15, (Vec)v, k, (Vec)v); }

static inline s128 Transform(const Matrix &m, s128 point)
{
    Vec v = (Vec)point;
    Vec r = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], v, 1, (Vec)m.row[0]);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[2], v, 4, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[3], v, 8, r);
    return (s128)r;
}

/* Moves a point by a velocity and applies the fall speed to the Y component. */
static inline void Advance(Vec4 &position, Vec4 &velocity, f32 fall, f32 dt)
{
    position.q = Add(position.q, Scale(velocity.q, dt));
    velocity[1] = velocity[1] - fall * dt;
}

extern "C" void func_00491DE0(Actor *p)
{
    u8 *base = (u8 *)p;
    s32 state = -1;
    if (!p->blocked && !(p->delay > 0.0f))
        state = p->state;
    switch (state) {
    case -1:
        break;
    case 0: {
        func_0010A73C(base + 0x26D0, 1);
        func_0010A744(base + 0x26D0, 1);
        func_0010EFE0(p->model, D_006C3250);
        Vec4 target;
        target.q = func_004960F4(p);
        func_00104470(p, 1);
        Motion motion;
        Vec4 &velocity = p->velocity;
        f32 duration = p->duration;
        f32 height = p->height;
        p->velocity.q = Scale(Sub(target.q, p->position.q), 1.0f / duration);
        p->fall = height;
        p->remaining = duration;
        motion.y = p->position[1];
        motion.end = 0.0f;
        motion.duration = duration;
        motion.start = p->start;
        motion.height = height;
        motion.speed = 10.0f;
        func_00105E98(&motion, 1);
        velocity[1] = motion.speed;
        func_0010D080(base + 0x560, p->position.q);
        func_0010CD64(base + 0x560, 0.3f);
        func_0010CD64(base + 0x1EF0, 0.3f);
        p->delay = 0.4f;
        break;
    }
    case 1:
        func_0010A73C(base + 0x26D0, 0);
        func_0010A744(base + 0x26D0, 0);
        Advance(p->position, p->velocity, p->fall, p->delta);
        p->remaining -= p->delta;
        if (p->remaining <= p->duration * 0.5f)
            func_00104470(p, 1);
        p->direction = func_00495A60(p);
        break;
    case 2: {
        Advance(p->position, p->velocity, p->fall, p->delta);
        if (p->remaining <= 0.1f) {
            func_00104470(p, 1);
            func_0010EFE0(p->model, D_006C3270);
        }
        p->remaining -= p->delta;
        p->direction = func_00495A60(p);
        Matrix m = p->vt->transform(p);
        func_00108C44(base + 0x29A0, Transform(m, m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f)), p,
                    Effect(20.0f, m2c_ee_vec4_bits(0.0f, -1.0f, 0.0f, 0.0f), p->position.q,
                           D_006C3990, D_006A2F28++), 5.0f);
        break;
    }
    case 3:
        Advance(p->position, p->velocity, p->fall, p->delta);
        if (p->remaining <= 0.0f) {
            func_00104470(p, 1);
            p->position[1] = 0.0f;
        }
        p->remaining -= p->delta;
        p->direction = func_00495A60(p);
        break;
    case 4:
        func_0010D080(base + 0x640, p->position.q);
        func_0010CD14(base + 0x640);
        func_0010CD14(base + 0x11A0);
        func_0010CD14(base + 0x1F70);
        func_00104470(p, 1);
        p->direction = func_00495A60(p);
        p->blocked = 1;
        p->pending = 0;
        break;
    case 5: {
        p->position[1] = 0.0f;
        s32 offset = 2 - func_00106668(p->position.q, func_00108830(), 0);
        s32 index = func_001058B4(func_00106610(0, 3, p->current / p->maximum) * 3 + offset);
        s32 choices[] = {5, 6, 7, 2, 3, 4};
        func_001043E8(p, choices[index], 1);
        p->active = 1;
        if (p->elapsed >= p->limit)
            func_001043E8(p, 7, 1);
        break;
    }
    }
}
