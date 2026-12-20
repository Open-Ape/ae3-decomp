#include "common.h"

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

/* matching device: extract the selected word after the three shift-register delay slots. */
inline ElemRef::operator f32() const
{
    u128 t;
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

/* Layout inferred from the component loop and the vector stride. */
struct State {
    u8 pad[0x80];
    Vec4 value, low, high, period;
    u8 gap[0x23], wrap;
};

extern "C" void func_00389D9C(State *p)
{
    if (p->wrap) {
        for (u32 i = 0; i < 4; ++i) {
            if (p->value[i] < 0.0f)
                p->value[i] = p->value[i] + p->period[i];
            else if (p->value[i] > p->period[i])
                p->value[i] = p->value[i] - p->period[i];
        }
    }
}
