/* matching device: -mvu0-use-vf1-vf31 for the VU0 builtins. */
#include "common.h"

namespace BlendedFrame {

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* The curve and channel layouts follow func_00166F00 and func_00162198. */
struct Curve {
    f32 (*fn)(f32);
    u8 reverse, invert;

    f32 eval(f32 t, f32 base, f32 delta)
    {
        if (reverse)
            t = 1.0f - t;
        f32 v = fn(t);
        f32 k;
        if (invert)
            k = 1.0f - v;
        else
            k = v;
        return base + delta * k;
    }
};

struct Channel {
    f32 base, delta;
    Curve *curve;
};

struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    v4sf r0, r1, r2, r3;
    Matrix() { func_00441F40(this); }
    Matrix(v4sf a, v4sf b, v4sf c, v4sf d) : r0(a), r1(b), r2(c), r3(d) {}
    Matrix &operator=(const Matrix &m)
    {
        r0 = m.r0;
        r1 = m.r1;
        r2 = m.r2;
        r3 = m.r3;
        return *this;
    }
};

struct Target {
    s32 index;
    void *state;
    v4sf r0, r1, r2, r3;
};

struct Emitter {
    u8 pad[0x20];
    v4sf axis[3];
    u8 pad50[0x20];
    v4sf origin, localAxis, worldAxis;
    u8 padA0[0x40];
    Channel distance, unused, blend;
};

/* matching device: pack W = 1 beside Z in a general register, keeping XYZ. */
static inline v4sf point(v4sf v)
{
    v4si zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(1.0f), "r"(v));
    return (v4sf)__builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w(zw), (v2di)v);
}

static inline v4sf scale(v4sf v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }

static inline v4sf add(v4sf a, v4sf b)
{
    v4sf r;
    r = __builtin_mips5900_vadd(15, a, b, r);
    return r;
}

static inline v4sf transform(Target *m, v4sf v)
{
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, m->r0, v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m->r1, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m->r2, v, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, m->r3, v, 8, o);
    return o;
}

static inline Matrix operator*(const Matrix &m, f32 k)
{
    Matrix r;
    r.r0 = scale(m.r0, k);
    r.r1 = scale(m.r1, k);
    r.r2 = scale(m.r2, k);
    r.r3 = scale(m.r3, k);
    return r;
}

static inline Matrix operator+(const Matrix &a, const Matrix &b)
{
    Matrix r;
    r.r0 = add(a.r0, b.r0);
    r.r1 = add(a.r1, b.r1);
    r.r2 = add(a.r2, b.r2);
    r.r3 = add(a.r3, b.r3);
    return r;
}

extern "C" v4sf func_00166F00(Emitter *, Target *, f32);

/* A blend of 0 gives the frame that follows the target, a blend of 1 the frame fixed in the world. */
extern "C" void func_001670CC(Emitter *self, Target *target, Matrix *out, f32 t)
{
    f32 distance = self->distance.curve->eval(t, self->distance.base, self->distance.delta);
    v4sf offset = func_00166F00(self, target, t);
    Matrix world;
    f32 blend = self->blend.curve->eval(t, self->blend.base, self->blend.delta);
    if (blend > 0.0f) {
        world.r0 = self->axis[0];
        world.r1 = self->axis[1];
        world.r2 = self->axis[2];
        world.r3 = add(point(add(self->origin, scale(self->worldAxis, distance))), offset);
        if (blend == 1.0f) {
            *out = world;
            return;
        }
    }
    Matrix local(target->r0, target->r1, target->r2,
        add(transform(target, point(scale(self->localAxis, distance))), offset));
    if (blend == 0.0f) {
        *out = local;
        return;
    }
    *out = local * (1.0f - blend) + world * blend;
}

} // namespace BlendedFrame
