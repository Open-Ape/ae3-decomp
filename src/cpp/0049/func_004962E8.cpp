#include "common.h"

struct Vec4;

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

/* matching device: the game's lane read (nop x3, mtsab, qfsrv, sll), as in src/vu0/0039/func_003900B8.cpp */
inline ElemRef::operator f32() const
{
    u128 t;
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct State {
    u8 pad[0xF0];
    Vec4 pos;
};

extern "C" s32 func_004962E8(State *self)
{
    f32 x = self->pos[0];
    f32 z = self->pos[2];
    return !(x < -105.0f || x > 105.0f || z < -55.0f || z > 65.0f);
}
