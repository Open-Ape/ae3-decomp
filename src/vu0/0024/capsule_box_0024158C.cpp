#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }
struct Vec4 { u128 q; };
struct Capsule { u8 pad0[0x20]; Vec4 start, delta; };

extern "C" {
void func_0023990C(s32 *, const Vec4 *, const Vec4 *, Capsule *);
void func_0024158C(Capsule *, s32 *);
}

/* matching device: single instructions for the absolute value, lane shift and float packing. */
static inline f32 fabs_(f32 x) { asm("abs.s %0,%1" : "=f"(x) : "f"(x)); return x; }
struct Lane {
    Vec4 *const vector;
    const s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    f32 get() const
    {
        u128 t;
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
        f32 f;
        asm("sll %0,%1,0" : "=r"(f) : "r"(t));
        return f;
    }
};
static inline u128 makeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* Queries with the box that encloses a capsule (a segment with a radius). */
void func_0024158C(Capsule *self, s32 *handle)
{
    Vec4 center, half;
    v4sf size, mid, ext, r;
    Lane last(&self->start, 3), lx(&self->delta, 0), ly(&self->delta, 1), lz(&self->delta, 2);
    mid = __builtin_mips5900_vmulf(15, F(self->delta.q), 0.5f, mid);
    mid = __builtin_mips5900_vadd(15, F(self->start.q), mid, mid);
    center.q = Q(mid);
    size = F(makeVec4(fabs_(lx.get()), fabs_(ly.get()), fabs_(lz.get()), 0.0f));
    f32 radius = last.get();
    ext = __builtin_mips5900_vmulf(15, size, 0.5f, ext);
    r = F(makeVec4(radius, radius, radius, 0.0f));
    ext = __builtin_mips5900_vadd(15, ext, r, ext);
    half.q = Q(ext);
    func_0023990C(handle, &center, &half, self);
}
