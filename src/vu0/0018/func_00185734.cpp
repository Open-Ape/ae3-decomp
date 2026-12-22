/* matching device: -mvu0-use-vf1-vf31 enables vector operations and the VU constant. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: take the reciprocal square root numerator from vf0.w. */
register Vec unit asm("vf0");

/* Replaces the W lane. */
static inline s128 SetW(s128 v, f32 w)
{
    m2c_ee_v4si zw;
    /* matching device: pack the float bits with the Z lane in a general register. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"((m2c_ee_v4si)v));
    zw = __builtin_mips5900_prot3w(zw);
    m2c_ee_v2di result = __builtin_mips5900_pcpyld((m2c_ee_v2di)zw, (m2c_ee_v2di)v);
    return (s128)result;
}

static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec Normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 Dot(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    f32 x;
    /* matching device: extract the low word of the dot product. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline s64 Different(s128 a, s128 b)
{
    s64 bits = (s64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    bits = ~bits;
    s64 result;
    /* matching device: keep the comparison result in a register before the branch. */
    asm("sltu %0,$0,%1" : "=r"(result) : "r"(bits));
    return result;
}

/* Whole-quadword access to a vector field. */
static inline s128 &Bits(Vec &v) { return *(s128 *)&v; }
static inline const s128 &Bits(const Vec &v) { return *(const s128 *)&v; }

struct Point { Vec position, delta; };
struct Pose {
    Point points[12];
    Vec center, previous;
    s128 plane;
    f32 size;
    u8 pad1B4[0x18];
    u16 contacts, turns;
};

/* Takes over the next pose, stores the point movements and counts sharp turns of the center. */
extern "C" void func_00185734(Pose *self, const Pose *next)
{
    for (s32 i = 0; i < 12; ++i) {
        self->points[i].delta = Sub(Add(next->points[i].position, next->center), Add(self->points[i].position, self->center));
        Bits(self->points[i].position) = Bits(next->points[i].position);
    }
    s128 center = Bits(self->center);
    s128 previous = Bits(self->previous);
    Bits(self->previous) = center;
    Vec before = Sub((Vec)center, (Vec)previous);
    s128 moved = SetW(Bits(next->center), 1.0f);
    s64 different = Different(center, previous);
    Bits(self->center) = moved;
    if (different) {
        Vec after = Sub((Vec)moved, (Vec)center);
        if (Dot(Normalized(after), Normalized(before)) < 0.5f)
            ++self->turns;
    }
}
