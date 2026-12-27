/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

register Vec vz asm("vf0");

struct Matrix { s128 rows[4]; };

/* Layout inferred from the loads: four heights and four points. Names are guesses. */
struct Object {
    u8 pad0[0xC];
    f32 y0;
    u8 pad10[0x14];
    f32 base;
    u8 pad28[4];
    f32 y1;
    u8 pad30[0x1C];
    f32 y2;
    u8 pad50[0x1C];
    f32 y3;
    u8 pad70[0x50];
    s128 points[4];
};

extern "C" {
s128 simd_Vector_with(s128, s32, f32);
void boss_Matrix_construct(Matrix *, s128, s128, s128, s128);
}

struct Lane {
    s128 *const vector;
    const s32 index;
    Lane(s128 *v, s32 i) : vector(v), index(i) {}
    void operator=(f32 value) const { s128 *v = vector; *v = simd_Vector_with(*v, index, value); }
};

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack two floating-point lanes without conversion. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack two floating-point lanes without conversion. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    zw = __builtin_mips5900_ppacw(zw, xy);
    return (s128)zw;
}

static inline s128 difference(const s128 &a, const s128 &b)
{
    Vec d;
    d = __builtin_mips5900_vsub(15, (Vec)a, (Vec)b, d);
    return (s128)d;
}

static inline s128 cross(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((Vec)a, (Vec)b), (Vec)b, (Vec)a);
}

static inline s128 normalized(s128 q)
{
    Vec v = (Vec)q;
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return (s128)d;
}

/* Matrix that tilts the platform by the different offsets of the springs at its four edges and shifts its height a
 * little. */
extern "C" Matrix *FloatFlorePlugin_getTilt(Matrix *out, Object *self)
{
    f32 rise = self->y1 - self->y0;
    f32 height = rise * 0.5f - self->base;
    s128 side = difference(self->points[1], self->points[0]);
    s128 front = difference(self->points[3], self->points[2]);
    Lane(&side, 1) = rise - self->base;
    Lane(&front, 1) = self->y3 - self->y2 - self->base;
    s128 up = normalized(cross(front, side));
    side = cross(up, front);
    side = normalized(side);
    front = cross(side, up);
    front = normalized(front);
    boss_Matrix_construct(out, side, up, front, MakeVec4(0.0f, height, 0.0f, 1.0f));
    return out;
}
