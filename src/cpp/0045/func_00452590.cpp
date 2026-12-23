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

/* matching device: the game's lane read (nop x3, mtsab, qfsrv, sll), as in src/vu0/0039/func_003900B8.cpp */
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

struct Param {
    u8 pad[8];
    u8 state[8];
    Vec4 *v;
    s32 axis;
    f32 low, high, step;
};
extern "C" s32 EntityHandle_isValid(void *);
extern "C" void func_00452590(Param *p)
{
    if (EntityHandle_isValid(p->state)) {
        (*p->v)[p->axis] = (f32)(*p->v)[p->axis] + p->step;
        if ((*p->v)[p->axis] > p->high)
            (*p->v)[p->axis] = p->high;
    }
}
