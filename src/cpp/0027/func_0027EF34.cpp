/* Copies a transform: x, y, z read lane by lane from the source vector (the game's ElemRef lane reader),
   then the four floats at 0x10. */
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

struct Src {
    Vec4 pos;
    f32 a, b, c, d;
};

struct Dst {
    f32 x, y, z;
    s32 pad;
    f32 a, b, c, d;
};

extern "C" void func_0027EF34(Dst *d, Src *s)
{
    d->x = s->pos[0];
    d->y = s->pos[1];
    d->z = s->pos[2];
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
    d->d = s->d;
}
