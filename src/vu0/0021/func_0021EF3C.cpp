#include "m2c_ee_packed.h"

extern "C" f32 func_0044BD5C(u128, s32);
extern "C" u128 func_0044BD80(u128, s32, f32);
struct Vec4;

typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32 v) const;
    void operator=(const ElemRef &other);
    bool operator<(f32 v) const;
    bool operator>(f32 v) const;
    void insert(f32 bits, s32 rot) const;
    /* Replace the lane in an already loaded value. */
    void put(u128 now, f32 v) const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: preserve the shift latency before extracting the selected lane. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: move the low word into a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline bool ElemRef::operator<(f32 v) const
{
    return (f32)*this < v;
}

inline bool ElemRef::operator>(f32 v) const
{
    return (f32)*this > v;
}

inline void ElemRef::put(u128 now, f32 v) const
{
    p->q = func_0044BD80(now, i, v);
}

inline void ElemRef::operator=(f32 v) const
{
    p->q = func_0044BD80(p->q, i, v);
}

inline void ElemRef::operator=(const ElemRef &other)
{
    f32 v = func_0044BD5C(other.p->q, other.i);
    p->q = func_0044BD80(p->q, i, v);
}

/* matching device: vector math uses VU0 and its constant unit register. */
register Vec unit asm("vf0");

inline void ElemRef::insert(f32 bits, s32 rot) const
{
    Pair old = (Pair)p->q;
    Pair mask = (Pair)(u128)0xFFFFFFFF;
    Pair word;
    /* matching device: keep the low word, then rotate its mask and value together. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(bits), "r"(mask));
    /* matching device: respect the shift register latency. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(rot));
    mask = __builtin_mips5900_pnor(mask, (Pair)(u128)0);
    p->q = (u128)__builtin_mips5900_por(__builtin_mips5900_pand(old, mask), word);
}

struct Matrix { Vec r[4]; };
extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00359E74(Matrix *, u128);
Matrix *func_00359F44(Matrix *, const Matrix *);
}

static inline Vec transform(const Matrix &m, Vec p)
{
    Vec t = __builtin_mips5900_vmulbc(15, m.r[0], p, 1, m.r[0]);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[2], p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.r[3], p, 8, t);
}

static inline Vec products(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline f32 project(Vec point, Vec axis)
{
    Vec s = __builtin_mips5900_vmul(15, axis, axis, axis);
    s = __builtin_mips5900_vaddbc(11, s, s, 2, s);
    s = __builtin_mips5900_vaddbc(15, s, s, 4, s);
    s = __builtin_mips5900_vmulf(15, axis, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, s, 1)), s);
    Vec result = products(point, s);
    f32 f;
    /* matching device: extract the low word of the dot product. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(result));
    return f;
}

/* matching device: keep the clamp paths inline with their lane temporaries. */
static inline __attribute__((always_inline)) void clamp(Vec4 &p, Vec4 &extent, s32 i, f32 &total)
{
    if (p[i] < -extent[i]) {
        f32 diff = p[i] + extent[i];
        total += diff * diff;
        p[i] = -extent[i];
    } else if (p[i] > extent[i]) {
        f32 diff = p[i] - extent[i];
        total += diff * diff;
        p[i] = extent[i];
    }
}

/* Squared distance from a point to an oriented box, with optional closest point. */
extern "C" f32 func_0021EF3C(u128 center, Vec4 extent, u128 rotation, u128 point, Vec *nearest)
{
    Matrix basis, tmp, inverse;
    Vec4 p;
    /* matching device: the lane stores preserve the unused W byte pattern in the scratch slot. */
    asm("" : "=m"(p.q));
    func_00441F40(&tmp);
    basis = *func_00359E74(&tmp, rotation);
    func_00441F40(&inverse);
    Matrix *back = func_00359F44(&inverse, &basis);
    tmp.r[0] = back->r[0];
    tmp.r[1] = back->r[1];
    tmp.r[2] = back->r[2];
    tmp.r[3] = back->r[3];
    Vec delta = __builtin_mips5900_vsub(15, (Vec)point, (Vec)center, (Vec)point);
    Vec local = transform(tmp, delta);
    /* matching device: the lane numbers exist before the first normalize. */
    s32 iy = 1;
    s32 rot = 16;
    s32 iz = 2;
    p[0].insert(project(local, (Vec)pack((f32)extent[0], 0.0f, 0.0f, 0.0f)), rot);
    p[iy] = project(local, (Vec)pack(0.0f, (f32)extent[iy], 0.0f, 0.0f));
    p[iz] = project(local, (Vec)pack(0.0f, 0.0f, (f32)extent[iz], 0.0f));
    f32 total = 0.0f;
    u128 start = p.q;
    bool below = p[0] < -extent[0];
    /* matching device: hold the point across the first test, so its copy stays in the argument register. */
    asm("" : "+r"(start));
    if (below) {
        f32 diff = p[0] + extent[0];
        total = diff * diff;
        p[0].put(start, -(f32)extent[0]);
    } else if (p[0] > extent[0]) {
        f32 diff = p[0] - extent[0];
        total = diff * diff;
        p[0] = extent[0];
    }
    clamp(p, extent, 1, total);
    clamp(p, extent, 2, total);
    if (nearest) {
        Vec q = transform(basis, (Vec)p.q);
        *nearest = __builtin_mips5900_vadd(15, q, (Vec)center, q);
    }
    return total;
}
