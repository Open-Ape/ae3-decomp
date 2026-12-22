/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins and -fno-sched-interblock keeps the constant
   argument behind the range test. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

extern "C" {
f32 func_0035A704(f32, s32);
f32 func_0036DA14(f32);
}

static inline f32 GetX(Vec v)
{
    f32 f;
    /* matching device: read the low word as a float without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 Dot(Vec a, Vec b)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, a, b, d);
    d = __builtin_mips5900_vaddbc(1, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(1, d, d, 4, d);
    d = __builtin_mips5900_vaddbc(1, d, d, 8, d);
    return GetX(d);
}

static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }
static inline Vec Negate(Vec a)
{
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return __builtin_mips5900_vsub(15, zero, a, a);
}

static inline Vec Normalize(Vec v)
{
    Vec s, t;
    s = __builtin_mips5900_vmul(15, v, v, s);
    t = __builtin_mips5900_vmulbc(15, unit, s, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, unit, s, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, unit, s, 4, t);
    s = __builtin_mips5900_vmaddbc(15, t, unit, s, 8, s);
    return __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, s, 8)), v);
}

/* Blends two unit quaternions along the shorter arc. Close ones are blended linearly. */
extern "C" Vec func_0035A8D0(const Vec *from, const Vec *to, f32 t)
{
    u128 target = *(const u128 *)to;
    f32 cosine = Dot(*from, (Vec)target);
    Words q = (Words)target;
    if (cosine < 0.0f) {
        cosine = -cosine;
        q = (Words)Negate((Vec)target);
    }
    if (cosine < 0.95f) {
        f32 angle = func_0035A704(cosine, 1);
        f32 sine = func_0036DA14(angle);
        f32 b = func_0036DA14(angle * t);
        f32 a = func_0036DA14(angle * (1.0f - t));
        return Scale(Add(Scale(*from, a), Scale((Vec)q, b)), 1.0f / sine);
    }
    return Normalize(Add(Scale(*from, 1.0f - t), Scale((Vec)q, t)));
}
