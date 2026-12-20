#include "common.h"

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    s32 i;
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
    /* matching device: preserve the three nops before the EE lane selection. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    if (__builtin_constant_p(i)) {
        __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    } else {
        /* matching device: only dynamic reads need the result in t7. */
        register f32 lane asm("t7");
        __asm__("sll %0,%1,0" : "=r"(lane) : "r"(t));
        f = lane;
    }
    return f;
}

/* Inferred from the two position vectors and the two sets of four color lanes. */
struct Widget {
    u8 pad[0x38];
    f32 position[3];
    u8 pad44[0x30];
    u32 colors[4];
    u8 pad84[0x20];
    s32 fieldA4, fieldA8;
    u8 padAC[0x94];
    Vec4 posOn, posOff, field160, colorOn, colorOff;
};

extern "C" void func_00258758(Widget *p, s32 enabled)
{
    u32 color = 0;
    if (enabled) {
        p->position[0] = p->posOn[0];
        p->position[1] = p->posOn[1];
        p->position[2] = p->posOn[2];
        for (int i = 0; i < 4; ++i)
            color |= (u32)(p->colorOn[i]) << (i * 8);
        p->fieldA4 = 0;
        p->fieldA8 = 3;
    } else {
        p->position[0] = p->posOff[0];
        p->position[1] = p->posOff[1];
        p->position[2] = p->posOff[2];
        for (int i = 0; i < 4; ++i)
            color |= (u32)(p->colorOff[i]) << (i * 8);
        p->fieldA4 = 0;
        p->fieldA8 = 0;
    }
    p->colors[0] = color;
    p->colors[1] = color;
    p->colors[2] = color;
    p->colors[3] = color;
}
