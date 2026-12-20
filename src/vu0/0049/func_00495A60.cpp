#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pair the remaining two words in the same order. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    u128 operator=(f32 f) const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

extern "C" u128 func_0044BD80(u128, s32, f32);

inline u128 ElemRef::operator=(f32 f) const
{
    return p->q = func_0044BD80(p->q, i, f);
}

/* matching device: -mvu0-use-vf1-vf31 enables the vector length and reciprocal square root. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant one for vrsqrt. */
register Vec unit asm("vf0");

static inline Vec LengthSquared(Vec v)
{
    Vec sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    return __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
}

static inline f32 X(Vec v)
{
    f32 x;
    /* matching device: copy the low word into a scalar before the square root. */
    asm("sll %0,%1,0" : "=r"(x) : "r"((s128)v));
    return x;
}

static inline Vec Normalize(Vec v, Vec sum)
{
    return __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(
        __builtin_mips5900_vrsqrt(unit, 8, sum, 1)), v);
}

static inline Vec SetY(Vec v, f32 y)
{
    v2di xy;
    /* matching device: insert a scalar in the second word without disturbing z and w. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"((s128)v));
    v2di zw = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

/* The position offset is inferred from the initial vector copy. */
struct Object { u8 pad[0xF0]; Vec4 pos; };

extern "C" u128 func_00108830();
extern "C" s128 func_00495A60(Object *p)
{
    Vec4 a = p->pos;
    Vec4 b = {func_00108830()};
    a[1] = 0.0f;
    ElemRef ref = b[1];
    u128 other = func_0044BD80(b.q, ref.i, 0.0f);
    Vec head = (Vec)other;
    /* matching device: reserve vf1 for the base. */
    register Vec base asm("vf1") = (Vec)a.q;
    /* matching device: store the second point once the base vector has loaded. */
    asm("sq %1,%0" : "=m"(b.q) : "r"(other), "j"(base));
    /* matching device: keep the difference in vf3 through the length calculation. */
    register Vec delta asm("vf3");
    /* matching device: schedule the subtraction after updating the point. */
    asm("vsub.xyzw %0,%1,%2" : "=&j"(delta) : "j"(head), "j"(base), "m"(b.q));
    /* matching device: keep the squared length in vf2 and the difference in vf3 through the reduction. */
    register Vec sum asm("vf2") = LengthSquared(delta);
    asm("" : "+j"(sum), "+j"(delta));
    Vec result;
    if (__builtin_sqrtf(X(sum)) < 0.1f) {
        result = (Vec)Pack(0.0f, 0.0f, 1.0f, 0.0f);
    } else {
        Vec flat = SetY(Normalize(delta, sum), 0.0f);
        result = (Vec)Normalize(flat, LengthSquared(flat));
    }
    return (s128)result;
}
