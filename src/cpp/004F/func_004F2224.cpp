#include "common.h"

struct Elem_004F2224 {
    u128 a, b;
    Elem_004F2224() {}
    Elem_004F2224(s32) : a(0), b(0) {}
};

struct C_004F2224 {
    Elem_004F2224 x[16];
    Elem_004F2224 y[16];
    C_004F2224();
};

C_004F2224::C_004F2224()
{
    s32 i;
    for (i = 0; i < 16; i++) {
        y[i] = Elem_004F2224(0);
        x[i] = Elem_004F2224(0);
    }
}
