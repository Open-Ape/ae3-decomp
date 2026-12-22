/* matching device: -mvu0-use-vf1-vf31 for the VU0 builtins. */
#include "common.h"

namespace BlendedPoint {

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

register v4sf vf0 asm("vf0");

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

struct Target {
    s32 index;
    void *state;
    v4sf r0, r1, r2, r3;
};

struct Emitter {
    u8 pad[0x70];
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

extern "C" v4sf func_00166F00(Emitter *, Target *, f32);

/* A blend of 0 gives the point that follows the target, a blend of 1 the point fixed in the world. */
extern "C" v4sf func_001673F8(Emitter *self, Target *target, f32 t)
{
    f32 distance = self->distance.curve->eval(t, self->distance.base, self->distance.delta);
    v4sf offset = func_00166F00(self, target, t);
    v4sf world = vf0;
    f32 blend = self->blend.curve->eval(t, self->blend.base, self->blend.delta);
    if (blend > 0.0f) {
        world = add(point(add(self->origin, scale(self->worldAxis, distance))), offset);
        if (blend == 1.0f)
            return world;
    }
    v4sf local = add(transform(target, point(scale(self->localAxis, distance))), offset);
    if (blend == 0.0f)
        return local;
    return point(add(scale(local, 1.0f - blend), scale(world, blend)));
}

} // namespace BlendedPoint
