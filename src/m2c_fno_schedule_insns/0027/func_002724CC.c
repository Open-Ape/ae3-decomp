#include "common.h"

extern u64 D_006ED728;
u64 *func_003AFD98(u64 *, s32, s32, s64, u32, s64);

u64 *func_002724CC(u64 *packet, u64 a, u64 b, u64 c, u64 d,
                   u64 xIn, u64 y, u64 z, u64 w, u64 state)
{
    /* matching device: hold x in s2 across the call and disable the first scheduling pass. */
    register u64 x asm("s2") = xIn;
    __asm__("" : "+r"(x));
    u64 *p = func_003AFD98(packet, 6, 0x10, 0, 0, 0x50000006);
    p[0] = 0xA400000000008001ULL;
    p[1] = D_006ED728;
    p[2] = 0x154;
    p[3] = state;
    p[4] = x;
    p[5] = a;
    p[6] = y;
    p[7] = b;
    p[8] = z;
    p[9] = c;
    p[10] = w;
    p[11] = d;
    return p + 12;
}
