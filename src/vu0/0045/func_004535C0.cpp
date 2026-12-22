/* matching device: -mvu0-use-vf1-vf31 is the flag set of the neighbouring camera handlers. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

struct Vec4;

/* One lane of a vector in memory. */
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* matching device: pack a pair of scalar words. */
static inline v4si Pair(f32 a, f32 b)
{
    v4si pair;
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(b), "r"(a));
    return pair;
}

static inline Vec Join(v4si xy, v4si zw) { return (Vec)__builtin_mips5900_ppacw(zw, xy); }

/* matching device: replace w with one while preserving the other three lanes. */
static inline Vec Point(v4si v)
{
    v4si tmp;
    asm("ppacw %0,%1,%2" : "=r"(tmp) : "r"(1.0f), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (Vec)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

static inline Vec Scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }
static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline Vec Normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, v);
    return d;
}

static inline Vec Lerp(Vec a, Vec b, f32 t)
{
    return Add(Scale(a, 1.0f - t), Scale(b, t));
}

/* matching device: min.s and max.s as one-instruction helpers, which fixes the operand order of the clamp. */
static inline f32 Larger(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 Smaller(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

struct Actor { u8 pad[0x30]; Vec4 position; };

/* The last two fields drive a shake that fades out over the remaining time. */
struct Camera {
    u8 pad[0x30];
    Vec eye;
    Vec target;
    u8 pad50[0x44];
    f32 shake;
    f32 time;
};

extern "C" {
extern bool D_00635548;
extern f32 D_00635488;
Actor *func_00221644(void);
/* matching device: declared as not throwing, unlike the matched definition. */
Vec func_00359D08() throw();
}

/* The camera pulls back as the actor moves along the corridor, then shakes for a while. */
extern "C" void func_004535C0(Camera *self)
{
    if (D_00635548)
        return;
    /* The four vectors share their scalar pairs. */
    v4si height = Pair(0.0f, 25.0f);
    v4si back = Pair(-160.0f, 0.0f);
    v4si ahead = Pair(160.0f, 0.0f);
    /* matching device: the zero pair is pinned to s0 and waits for the first pair (unused operand). */
    register v4si none asm("$16");
    asm("ppacw %0,%1,%1" : "=r"(none) : "r"(0.0f), "r"(height));
    Vec farEye = Join(height, back);
    Vec nearEye = Join(height, none);
    Vec nearTarget = Join(none, ahead);
    Vec farTarget = Join(none, none);
    Vec4 at = func_00221644()->position;
    f32 t = 1.0f - (at[2] + 100.0f) * 0.005f;
    t = Smaller(Larger(0.0f, t), 1.0f);
    self->eye = Lerp(nearEye, farEye, t);
    self->target = Lerp(nearTarget, farTarget, t);
    if (self->time >= 0.0f) {
        f32 dt = D_00635488;
        Vec direction = Normalize(func_00359D08());
        self->eye = Add(Point((v4si)self->eye), Scale(direction, self->shake));
        self->shake -= self->shake / self->time * dt;
        self->time -= dt;
    }
}
