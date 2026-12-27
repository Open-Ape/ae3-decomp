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

/* matching device: extract a vector lane with mtsab and qfsrv, then read its low word. */
inline ElemRef::operator f32() const
{
    u128 t;
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Obj {
    u8 pad[0x260];
    Vec4 pos;
    u8 gap[0x20];
    Obj *other;
};

/* Distance between the two fighters along the fighting line, in units of the arena; used for hits, the camera and the
 * computer's decisions. */
extern "C" f32 ApeFistChar_getOpponentDistance(Obj *p)
{
    return __builtin_fabsf(p->other->pos[0] - p->pos[0]);
}
