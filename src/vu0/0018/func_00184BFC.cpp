/* matching device: -mvu0-use-vf1-vf31 enables vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: take the reciprocal square root numerator from vf0.w. */
register Vec unit asm("vf0");

static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec Scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }

static inline Vec DotLanes(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline f32 Dot(Vec a, Vec b)
{
    f32 x;
    /* matching device: extract the low word of the dot product. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(DotLanes(a, b)));
    return x;
}

static inline Vec Normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* matching device: replace the W lane with one while preserving XYZ. */
static inline Vec WithOne(Vec v)
{
    s128 high = m2c_ee_ppacw_bits(1.0f, v);
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(high), (s128)v);
}

/* matching device: name the result as a second output so that clearing it stays after the comparison. */
#define DIFFERENT(a, b, result) __extension__ ({ \
    s64 bits_ = ~(s64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b)); \
    s64 different_; \
    asm("sltu %0,$0,%2" : "=r"(different_), "=r"(result) : "r"(bits_)); \
    different_; \
})

struct Point { Vec position, delta; };

/* Three points around a center. */
struct Triangle {
    Point points[3];
    s128 center, previous, plane;
    u8 pad90[8];
    f32 size;
};

struct Hit {
    Vec point, normal;
    u8 pad20[0xC];
    bool found;
};

extern "C" {
extern const s8 D_006CFFE8[3];
void func_002903B8(Hit *, s128, s128, s32, s32, u8, f32);
void func_0029023C(Hit *, Vec, Vec, s32, s32, s32);
s128 func_0044C3C8(s128, f32);
}

/* Sweeps the center, then each edge, and bounces the points that touch. Returns a mask of those points. */
extern "C" s32 func_00184BFC(Triangle *self, Triangle *other, bool bounce, s32 owner, u8 mode)
{
    s32 mask = 0;
    Hit hit;
    s128 to = self->center, from = self->previous;
    func_002903B8(&hit, from, to, owner, 0, mode, self->size);
    s32 result;
    if (!hit.found) {
        result = 0;
        goto done;
    }
    self->plane = func_0044C3C8((s128)hit.normal, -Dot(hit.normal, hit.point));
    {
        s64 different = DIFFERENT(self->plane, m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f), result);
        result = 0;
        if (!different)
            goto done;
    }
    for (s32 i = 0; i < 3; ++i) {
        Hit edge;
        Vec p = self->points[i].position;
        Vec q = self->points[D_006CFFE8[i]].position;
        Vec center = (Vec)self->center;
        Vec side = Sub(q, p);
        func_0029023C(&edge, Add(Add(q, center), side), Add(p, center), owner, 0, 0);
        if (edge.found) {
            mask |= 1 << i;
            if (bounce) {
                Vec d = Sub(Add(self->points[i].position, (Vec)self->center),
                            Add(other->points[i].position, (Vec)other->center));
                f32 length = __builtin_sqrtf(Dot(d, d)) * 0.75f;
                Vec dir = Normalized(d);
                Vec normal = WithOne(edge.normal);
                f32 k = Dot(normal, dir);
                Vec away = Normalized(Sub(Scale(normal, k + k), dir));
                self->points[i].position = Sub(Sub(edge.point, Scale(away, length)), (Vec)self->center);
                other->points[i].position = Sub(edge.point, (Vec)other->center);
            }
        }
    }
    result = mask;
done:
    return result;
}
