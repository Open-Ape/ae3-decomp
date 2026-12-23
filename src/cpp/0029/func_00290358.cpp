// Constructor of a registration record: registers itself and its four result fields with the dispatcher
// D_00691FD4 under a channel bit and keeps whether that worked. Retail keeps both constructor copies: the
// base-object one (C2) at 0x00290358 and the complete-object one (C1) at 0x002903B8.
#include "common.h"

struct B_00290358;
extern "C" {
extern void **D_00691FD4;
u8 func_002446AC(void **, u128, u128, f32, B_00290358 *, void *, s32 *, s32 *, s32 *, u8, s32, u8);
}

struct B_00290358 {
    u8 pad0[0x10];
    u8 f10[0x10];
    s32 f20;
    s32 f24;
    s32 f28;
    u8 ok;
    B_00290358(u128 a, u128 b, s32 c, s32 bit, u8 d, f32 radius);
};

B_00290358::B_00290358(u128 a, u128 b, s32 c, s32 bit, u8 d, f32 radius)
{
    ok = func_002446AC(D_00691FD4, a, b, radius, this, f10, &f20, &f24, &f28, 1 << bit, c, d);
}
