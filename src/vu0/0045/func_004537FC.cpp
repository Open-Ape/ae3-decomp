#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 is the flag set of the neighbouring camera handlers. */
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Vec4;

extern "C" u128 func_0044BD80(u128, s32, f32);

/* One lane of a vector in memory. */
struct ElemRef {
    Vec4 *const p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    void operator=(f32 f) const;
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

inline void ElemRef::operator=(f32 f) const
{
    p->q = func_0044BD80(p->q, i, f);
}

/* matching device: replace w with one while preserving the other three lanes. */
static inline u128 Point(const u128 &v)
{
    u128 c = v;
    v4si tmp;
    asm("ppacw %0,%1,%2" : "=r"(tmp) : "r"(1.0f), "r"(c));
    tmp = __builtin_mips5900_prot3w(tmp);
    tmp = (v4si)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)c);
    return (u128)tmp;
}

/* matching device: min.s and max.s as one-instruction helpers, which changes how the range limit is scheduled. */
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
struct Camera { u8 pad[0x30]; Vec4 eye; };

extern "C" Actor *func_00221644(void);

/* The camera follows the actor at a scaled distance. Depth is limited to the range 0 to 1 before scaling. */
extern "C" void func_004537FC(Camera *self)
{
    Vec4 at = func_00221644()->position;
    Vec4 out;
    f32 x = at[0];
    f32 z = at[2];
    f32 y = at[1];
    z = Larger(Smaller((z - 375.0f) * (1.0f / 400.0f), 1.0f), 0.0f);
    y = y * (1.0f / 400.0f);
    x = (x + 80.0f) * (1.0f / 160.0f);
    out.q = Point(self->eye.q);
    out[2] = z * 400.0f + 310.0f;
    out[0] = x * 120.0f + -60.0f;
    out[1] = y * 400.0f + 20.0f;
    self->eye = out;
}
