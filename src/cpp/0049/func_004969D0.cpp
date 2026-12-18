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

struct State {
    u8 pad[0xF0];
    Vec4 pos;
    u8 gap[0x24];
    f32 timer;
    u8 gap2[0x10];
    f32 target;
};
extern "C" void func_001043E8(void *, s32, u8);
extern "C" void func_004969D0(State *self)
{
    if (self->pos[0] > self->target)
        self->pos[0] = (f32)self->pos[0] - 0.5f;
    else {
        self->pos[0] = self->target;
        func_001043E8(self, 1, 1);
    }
    if (self->timer < 0.0f)
        self->timer += 0.1f;
}
