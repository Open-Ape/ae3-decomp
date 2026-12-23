#include "text_panel.h"

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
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
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: transfer the selected low word. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

extern "C" u128 func_0044BD80(u128, s32, f32);

inline void ElemRef::operator=(f32 f) const
{
    p->q = func_0044BD80(p->q, i, f);
}

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline u128 withHeight(u128 v, f32 y)
{
    v4si pair;
    /* matching device: interleave a scalar float with the vector. */
    __asm__("pextlw %0,%1,%2" : "=r"(pair) : "r"(y), "r"(v));
    v4si lo = __builtin_mips5900_prot3w(pair);
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (v2di)lo);
}

/* The place and the size of the next letter of a reading. */
extern "C" u128 func_004CB644(TextPanel *self)
{
    Vec4 v = *(Vec4 *)&self->wordStart;
    f32 scale = self->style.readingScale;
    f32 extra = v[2] * (1.0f - scale) * 0.66f;
    v[2] = v[2] * scale * 0.66f;
    v[3] = v[3] * scale * 0.66f;
    v[1] = v[1] - 15.0f;
    v[1] = v[1] + self->style.readingY;
    v[0] = self->wordMiddle - self->readingLetter * 18.0f * 0.5f + (u32)self->letter * 18.0f + extra * 0.5f;
    return withHeight(v.q, 100.0f);
}
