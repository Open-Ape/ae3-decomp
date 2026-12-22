/* matching device: -mvu0-use-vf1-vf31 for the two matrix transforms. */
#include "m2c_ee_packed.h"

namespace EmitterEvaluation {

typedef float Vec __attribute__((vector_size(16)));

struct Curve;
struct State;
struct Matrix { s128 r[4]; };

extern "C" {
f32 func_0049DAC0(Curve *, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00162BC4(State *, Matrix *, Matrix *);
}

/* The Japanese version has no generator of its own for the effects: it draws from the shared one. */
#ifdef VERSION_SCPS_15096
extern "C" {
extern u8 D_00698E48[];
f32 func_0036F4D4(void *);
}
static inline f32 randomUnit() { return func_0036F4D4(D_00698E48); }
#else
extern "C" f32 func_00168DAC();
static inline f32 randomUnit() { return func_00168DAC(); }
#endif

/* Curve and sample layouts follow the initialization in func_00162198. */
struct Curve {
    f32 (*fn)(f32);
    u8 reverse, invert, relative, pad;
    f32 start, startMax, end, endMax;

    /* matching device: pass the first upper bound by reference and materialize later ones on demand. */
    f32 eval(f32 t, f32 base, f32 delta, const f32 &one = 1.0f)
    {
        if (reverse)
            t = one - t;
        f32 v = fn(t);
        f32 k;
        if (invert)
            k = one - v;
        else
            k = v;
        return base + delta * k;
    }
};

struct Span {
    f32 base, upper, delta, deltaMax;
    Curve *curve;

    f32 sample(f32 t, f32 lo)
    {
        f32 hi = func_0049DAC0(curve, t, upper, deltaMax);
        return lo + (hi - lo) * randomUnit();
    }
};

struct Sample {
    f32 base, delta;
    Curve *curve;
};

struct Source {
    u8 pad[0x3C];
    f32 duration;
};
struct Owner {
    u8 pad[0x50];
    Matrix matrix;
    u8 pad90[0x30];
    f32 x, y;
};
struct State {
    void *vt;
    Source *source;
    Owner *owner;
    s32 w0C;
    f32 elapsed;
    u8 pad14[12];
    Span span[5];
    Sample channel[2];
};
struct Result {
    Source *source;
    State *state;
    u8 pad[8];
    Matrix matrix;
    u8 pad50[0x40]; /* Includes the three vector symbols at +0x60 through +0x80. */
    /* matching device: read the stored lifetime back for the rejection test. */
    volatile f32 life;
    f32 speed, a, b, x, y;
};

extern "C" {
extern s8 D_007312E8;
extern Result D_007312F0;
extern Vec D_00731350;
extern s128 D_00731360, D_00731370;
}

/* matching device: use the VU0 accumulator for the four matrix rows. */
static inline s128 transform(Matrix *m, s128 v)
{
    Vec p = (Vec)v;
    Vec acc = __builtin_mips5900_vmulbc(15, (Vec)m->r[0], p, 1, p);
    acc = __builtin_mips5900_vmaddbc(15, acc, (Vec)m->r[1], p, 2, acc);
    acc = __builtin_mips5900_vmaddbc(15, acc, (Vec)m->r[2], p, 4, acc);
    return (s128)__builtin_mips5900_vmaddbc(15, acc, (Vec)m->r[3], p, 8, p);
}

/* matching device: clear W with a packed word pair, retaining XYZ. */
static inline s128 direction(s128 v)
{
    s128 zw = m2c_ee_ppacw_bits(0.0f, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(zw), v);
}

static inline void setRows(Matrix *m, s128 a, s128 b, s128 c, s128 d)
{
    m->r[0] = a;
    m->r[1] = b;
    m->r[2] = c;
    m->r[3] = d;
}

extern "C" Result *func_00162C5C(State *self, u8 reuse)
{
    if (!D_007312E8) {
        func_00441F40(&D_007312F0.matrix);
        D_007312E8 = 1;
    }
    f32 fraction = 0.0f;
    if (self->source->duration != 0.0f)
        fraction = self->elapsed / self->source->duration;

    /* matching device: separate the division from the lower bound reload. */
    while (0) {}
    f32 one = 1.0f;
    f32 t;
    /* matching device: schedule the lower clamp alongside the upper bound load. */
    asm("max.s %0,%1,%2" : "=f"(t) : "f"(fraction), "f"(0.0f));
    Curve *curve = self->span[0].curve;
    /* matching device: keep the clamped time and upper bound in separate registers. */
    asm("" : "+f"(one), "+f"(t));
    Span *range = &self->span[0];
    t <?= one;
    /* matching device: finish the clamp before fetching the first range values. */
    asm("");
    D_007312F0.life = range->sample(t,
        curve->eval(t, self->span[0].base, self->span[0].delta, one));
    /* matching device: place the null return after the successful path to fill the branch slot. */
    if (D_007312F0.life <= 0.0f)
        goto fail;

    {
        D_007312F0.state = self;
        D_007312F0.source = self->source;
        if (!reuse) {
            D_007312F0.x = self->owner->x;
            D_007312F0.y = self->owner->y;
            f32 *a = &D_007312F0.a;
            *a = self->channel[0].curve->eval(t, self->channel[0].base, self->channel[0].delta);
            D_007312F0.b = self->channel[1].curve->eval(t, self->channel[1].base, self->channel[1].delta);
        }
        D_007312F0.speed = self->span[4].sample(t,
            self->span[4].curve->eval(t, self->span[4].base, self->span[4].delta));

        Matrix pitch, yaw, rotation;
        Matrix *pitchRows = &pitch;
        func_00441F40(&pitch);
        func_00441F40(&yaw);
        {
            f32 angle = randomUnit();
            angle *= 3.1415927f;
            angle += angle;
            f32 s = func_0036DA14(angle);
            f32 c = func_0036DBF4(angle);
            /* matching device: pack the first row in a general register. */
            s128 row0 = m2c_ee_vec4_bits(c, 0, -s, 0);
            s128 row1 = func_0044BD3C(0, 1, 0, 0);
            s128 row2 = func_0044BD3C(s, 0, c, 0);
            s128 row3 = func_0044BD3C(0, 0, 0, 1);
            setRows(&yaw, row0, row1, row2, row3);
        }

        {
            f32 angle = self->span[3].sample(t,
                self->span[3].curve->eval(t, self->span[3].base, self->span[3].delta)) * 3.1415927f;
            f32 s = func_0036DA14(angle);
            f32 c = func_0036DBF4(angle);
            /* matching device: pack the first row in a general register. */
            s128 row0 = m2c_ee_vec4_bits(1, 0, 0, 0);
            s128 row1 = func_0044BD3C(0, c, s, 0);
            s128 row2 = func_0044BD3C(0, -s, c, 0);
            s128 row3 = func_0044BD3C(0, 0, 0, 1);
            setRows(pitchRows, row0, row1, row2, row3);
        }

        func_00162BC4(self, &self->owner->matrix, &D_007312F0.matrix);
        func_00441F40(&rotation);
        func_00441F70(&rotation, &yaw, &pitch);
        /* matching device: pack the up vector before the VU0 transform. */
        s128 local = direction(transform(&rotation, m2c_ee_vec4_bits(0, 1, 0, 1)));
        Matrix *world = &D_007312F0.matrix;
        D_00731350 = (Vec)world->r[3];
        D_00731360 = local;
        D_00731370 = direction(transform(world, local));
    }
    return &D_007312F0;

fail:
    return 0;
}

} // namespace EmitterEvaluation
