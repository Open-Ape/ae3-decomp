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

/* Inferred from the two state tests and the vector lane access. */
struct State {
    u8 pad[0x870];
    Vec4 pos;
    u8 gap[0x132], active;
    u8 gap9B3[0x2FD], played;
};
struct Name { s128 part[2]; };

extern "C" {
extern Name D_0071E970;
extern f32 D_00635488;
void func_0020C0F8(f32, f32, f32, f32);
s32 func_00362178(const Name *);
s32 func_00394F9C(State *, s32);

void func_003969F0(State *p, u8 active)
{
    Vec4 &v = p->pos;
    if (((p->active ^ 1) | active) == 0 && v[1] < -20.0f) {
        func_0020C0F8(2.0f, 1.0f, D_00635488 * 12.0f, 1.5f);
        func_00394F9C(p, 1);
    }
    if ((p->active | (active ^ 1)) == 0 && !p->played) {
        Name name = D_0071E970;
        func_00362178(&name);
        p->played = 1;
    }
    p->active = active;
}
}
