/* matching device: -Os -G0 -mvu0-use-vf1-vf31 keeps positions and offsets in VU registers. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: read the VU zero and unit lanes from vf0. */
register Vec vz asm("vf0");

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the first pair of lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the second pair of lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

/* The identity matrix is built in a local before its rows are copied to the call. */
struct Vec4 {
    union { Words v; Pair d; };
};

struct Matrix {
    Vec4 r[4];
    Matrix();
    void unit()
    {
        Pair z = (Pair)(s128)0;
        Pair r3 = __builtin_mips5900_pcpyud(z, (Pair)__builtin_mips5900_prot3w((Words)vz));
        r[3].v = (Words)r3;
        Pair r1 = __builtin_mips5900_pcpyud(r3, z);
        r[1].d = r1;
        Words r0 = __builtin_mips5900_prot3w((Words)r1);
        r[0].d = (Pair)r0;
        Words r2 = __builtin_mips5900_prot3w(r0);
        r[2].d = (Pair)r2;
    }
};

struct M44 {
    Pair r0;
    Pair r1;
    Pair r2;
    Words r3;
};

static inline M44 Unit()
{
    Matrix m;
    M44 t;

    m.unit();
    t.r0 = m.r[0].d;
    t.r1 = m.r[1].d;
    t.r2 = m.r[2].d;
    t.r3 = m.r[3].v;
    return t;
}

extern "C" void collision_addBox(s32, s128, const M44 &, s128, void *, s32);
extern "C" Vec *PathMotion_getPosition(char *);

/* Owner and state layouts are inferred from the position, offset and counter accesses. */
struct Owner {
    u8 pad[8];
    char *actor;
    u8 padC[0x284];
    Vec offset;
};
struct VFlowState {
    u8 pad[0x14];
    Owner *owner;
    u8 pad18[0x48];
    u8 active;
    u8 pad61[0x2F];
    Vec pos;
    s32 count;
};

extern "C" void VFlowState_onPreDraw(VFlowState *s)
{
    f32 depth = 30.0f;
    if (!s->active) {
        Vec p = *PathMotion_getPosition(s->owner->actor + 0x390);
        char *actor = s->owner->actor;
        s->pos = Add(Add(p, s->owner->offset), Pack(0.0f, 0.0f, 25.0f, 0.0f));
        collision_addBox(1, (s128)s->pos, Unit(), (s128)(Words)Pack(20.0f, 40.0f, depth, 1.0f), actor, 0);
    } else if (++s->count < 7) {
        char *actor = s->owner->actor;
        collision_addBox(1, (s128)s->pos, Unit(), (s128)(Words)Pack(20.0f, 40.0f, depth, 1.0f), actor, 0);
    }
}
