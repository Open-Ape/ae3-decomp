/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins; -fno-sched-interblock keeps each lane
   comparison in its own block. */
/* Tests whether a point lies inside a view: no lane of its clip position may be below minus the point's W. Also
   reports the point's depth through the second matrix. Names are inferred from this use. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
register v4sf vf0 asm("vf0");

/* Reads the low word of a quadword as a scalar. */
static inline f32 LowWord(v4si bits)
{
    f32 f;
    /* matching device: the sll keeps the lane sign-extended in a general register. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(bits));
    return f;
}

static inline f32 GetLane(u128 bits, s32 index)
{
    v4si t;
    /* matching device: the lane is shifted down with the quadword funnel shift; the nops are the
       padding the game's lane helper carries before the shift amount is set. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(bits));
    return LowWord(t);
}

static inline v2di HighHalf(u128 v) { return __builtin_mips5900_pcpyud((v2di)v, (v2di)(u128)0); }
static inline f32 GetZ(u128 v) { return LowWord((v4si)HighHalf(v)); }
static inline f32 GetW(u128 v) { return LowWord(__builtin_mips5900_prot3w((v4si)HighHalf(v))); }

struct Vec4;

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *vector;
    s32 index;

    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    /* matching device: the reference is built in memory, but the lane is read from the vector's register copy. */
    f32 Of(u128 bits) const { return GetLane(bits, index); }
};

struct Vec4 {
    u128 q;

    Lane operator[](s32 i) { return Lane(this, i); }
};

struct Matrix { u128 x, y, z, w; };

/* matching device: the rows are passed by value so that every load keeps the object's own base register. */
static inline u128 Transform(u128 x, u128 y, u128 z, u128 w, u128 p)
{
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, (v4sf)x, (v4sf)p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)y, (v4sf)p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)z, (v4sf)p, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, (v4sf)w, vf0, 8, o);
    return (u128)o;
}

struct View {
    u8 pad00[0x10];
    Matrix clip;
    Matrix local;
};

/* matching device: the first lane is read by the caller, before it stores the depth; only its reference is built here. */
static inline u8 AnyBelow(Vec4 &v, u128 bits, f32 first, f32 limit)
{
    if ((v[0], first) < limit || v[1].Of(bits) < limit || v[2].Of(bits) < limit || v[3].Of(bits) < limit)
        return true;
    return false;
}

extern "C" bool func_0051CE88(View *self, u128 point, f32 *depth)
{
    u128 local = Transform(self->local.x, self->local.y, self->local.z, self->local.w, point);
    u128 bits = Transform(self->clip.x, self->clip.y, self->clip.z, self->clip.w, point);
    Vec4 clip;
    clip.q = bits;
    f32 limit = -GetW(point);
    f32 first = GetLane(bits, 0);
    f32 z = GetZ(local);
    if (depth)
        *depth = z;
    u8 outside = AnyBelow(clip, bits, first, limit);
    /* matching device: keep the clip vector's address live through the last comparison. */
    asm("" : : "r"(&clip));
    return !outside;
}
