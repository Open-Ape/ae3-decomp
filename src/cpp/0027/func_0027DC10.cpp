// Constructor of the class with vtable D_006AF778: zero position, the two default vectors (0, -0.008, 0, 0) and
// (0, -20, 0, 0), and the limits 500 and 300. Retail keeps both constructor copies: the base-object one (C2) at
// 0x0027DC10 and the complete-object one (C1) at 0x0027DC64.
#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

struct Vec {
    v4si v;
    Vec() {}
    Vec(f32 x, f32 y, f32 z, f32 w)
    {
        v4si xy;
        register v4si zw asm("$14"); /* matching device: register pin */
        __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        v = __builtin_mips5900_ppacw(zw, xy);
    }
};

extern "C" {
extern char D_006AF778[];
}

struct C_006AF770 {
    void *vtbl;
    u128 f10;
    Vec f20;
    Vec f30;
    s32 f40;
    s32 f44;
    C_006AF770();
};

C_006AF770::C_006AF770() : f20(0.0f, -0.008f, 0.0f, 0.0f), f30(0.0f, -20.0f, 0.0f, 0.0f)
{
    vtbl = D_006AF778;
    f44 = 300;
    f40 = 500;
    f10 = 0;
}
