// Constructor of a two-word handle: clears it and registers it with the dispatcher D_00691FD4 under a channel bit.
// Retail keeps both constructor copies: the base-object one (C2) at 0x00290418 and the complete-object one (C1) at
// 0x0029045C.
#include "common.h"

extern "C" {
extern void **D_00691FD4;
void func_002446E4(void **object, u128 a, f32 radius, void *b, unsigned char c, int unused, unsigned char d);
}

struct B_00290418 {
    s32 f0;
    s32 f4;
    B_00290418(u128 a, s32 b, s32 bit, u8 d, f32 radius);
};

B_00290418::B_00290418(u128 a, s32 b, s32 bit, u8 d, f32 radius)
{
    f0 = 0;
    f4 = 0;
    func_002446E4(D_00691FD4, a, radius, this, 1 << bit, b, d);
}
