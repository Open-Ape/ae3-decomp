#include "common.h"

/* The allocation size and two 32-byte copies suggest these layouts. */
struct Name { u128 a, b; };
struct Entry230 { u8 data[0x230]; };

extern "C" void func_005E8AA0(Entry230 *, s32, s32, s32, u128, u128, s32, s32,
                              s32, s32, const Name &, const Name &, u8);

extern "C" Entry230 *func_0037D454(s32 a, s32 b, s32 c, u128 x, u128 y, s32 d, s32 e,
                                    u8 f, u8 g, const Name &first, const Name &second, u8 h)
{
    Name n1 = first;
    Name n2 = second;
    Entry230 *p = new Entry230;
    /* matching device: keep the first byte argument in s1 across allocation. */
    register u32 flag asm("s1") = f;
    asm("" : "+r"(flag));
    func_005E8AA0(p, a, b, c, x, y, d, e, flag, g, n1, n2, h);
    return p;
}
