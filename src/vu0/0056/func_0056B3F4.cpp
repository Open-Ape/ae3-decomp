#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

/* Layouts inferred from the uses below and from the neighbouring states. */
struct Name { s128 lo, hi; };
struct Model {
    u8 pad[0x40];
    Vec position, forward;
    u8 pad60[0xBD];
    bool visible;
    void setVisible(bool on) { visible = on; }
};
struct Timer { Model *model; f32 markers[6]; s32 count; f32 speed, inverse; };
struct Body { u8 pad[0x14]; Model *model; u8 pad18[8]; void *target; };
struct Limits { u8 pad[0x20]; Name animation; u8 pad40[0x40]; Name effect; f32 speed; };
template <class Self> struct StateMachine {
    typedef s32 (Self::*State)(s32);
    void *vt;
    Body *body;
    State state;

    State change(State next) { return state = next; }
};
struct Mover : StateMachine<Mover> {
    Limits *limits;
    Timer timer;
    bool started, finished;

    s32 follow(s32) asm("func_0056B5D0");
};

extern "C" {
s32 func_00276780(Model *, const Name *);
Timer func_003138C4(Model *, const Name *, f32);
s32 func_00313C08(Timer *);
s32 func_00316174(Mover *, s32);
/* matching device: the vector is returned as floats here; the definition returns an integer quadword. */
Vec func_003167D4(void *);
/* matching device: the vector is passed as floats here; the definition takes an integer quadword. */
void func_00276538(Model *, Vec);
}

static inline s32 blank(s128 a)
{
    s128 equal = m2c_ee_pceqw(a, 0);
    u64 different = ~(u64)m2c_ee_ppach(0, equal);
    s32 result;
    /* matching device: test all four packed lanes with one unsigned comparison. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(different));
    return result;
}

static inline Vec setY(Vec v, f32 y)
{
    s128 lo;
    /* matching device: interleave the new Y with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), lo);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }

extern "C" s32 func_0056B3F4(Mover *m, s32 arg)
{
    Body *body = m->body;
    Model *model = body->model;
    Timer *timer = &m->timer;

    if (!timer->model) {
        u8 *limits = (u8 *)m->limits;
        const Name *effect = (const Name *)(limits + 0x80);
        /* matching device: both halves are read from the parameter block and the flag is tested as a byte. */
        s32 empty = 0;
        if (blank(effect->lo))
            empty = blank(*(const s128 *)(limits + 0x90)) != 0;
        if (!(empty & 255)) {
            func_00276780(model, effect);
            m->started = true;
        }
        Timer t = func_003138C4(model, &m->limits->animation, m->limits->speed);
        *timer = t;
        return 0;
    }
    if (func_00313C08(timer)) {
        m->finished = true;
        model->setVisible(true);
        m->change(&Mover::follow);
        return func_00316174(m, arg);
    }
    Vec direction = normalized(setY(sub(func_003167D4(body->target), model->position), 0.0f));
    func_00276538(model, add(model->forward, scale(direction, 0.75f)));
    return 0;
}
