#include "common.h"

struct Elem_0025EC1C {
    s32 m0;
    s32 m4;
    u8 pad8[0x30 - 8];
    f32 f30;
    u8 pad34[0x40 - 0x34];
    Elem_0025EC1C() : m0(0), m4(0), f30(1.0f) {}
};

struct Obj_0025EC1C {
    u8 pad0[8];
    Elem_0025EC1C *arr;
    u32 n;
};

extern "C" void func_0025EC1C(Obj_0025EC1C *o, u32 n)
{
    Elem_0025EC1C *&a = o->arr;
    if (a == 0) {
        a = new Elem_0025EC1C[n];
        o->n = n;
    }
}
