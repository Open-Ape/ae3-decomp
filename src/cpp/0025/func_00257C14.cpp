// Constructor (vtable D_006AF3D0) on the base built by func_00256CA8, with an embedded body built by
// func_0038C780: clears f80, configures itself through func_00256DA4(2, 1, 0, 0) and zeroes its position.
// Retail keeps both constructor copies: the base-object one (C2) at 0x00257C14 and the complete-object one (C1)
// at 0x00257C78.
#include "common.h"
typedef int v4si __attribute__((vector_size(16)));
extern "C" void func_00256DA4(void *, s32, s32, s32, s32);
struct B_00256CA8 {
    B_00256CA8();
    virtual void key();
    u8 pad04[0x1C];
};
struct B_0038C780 {
    u8 pad[0x50];
    B_0038C780();
};
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}
struct C_006AF3C8 : B_00256CA8 {
    v4si pos;
    B_0038C780 body;
    s32 f80;
    C_006AF3C8();
    virtual void key();
};

C_006AF3C8::C_006AF3C8() : f80(0)
{
    func_00256DA4(this, 2, 1, 0, 0);
    pos = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
}
