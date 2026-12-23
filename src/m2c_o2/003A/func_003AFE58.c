#include "common.h"

u64 *func_003AFDD8(u64 *p, u16 a, u8 b, u32 c);

u64 *func_003AFE58(u64 *p, u64 a, u64 b) {
    p[2] = 0x1000000000008001ULL;
    p[3] = 0xE;
    p[4] = b;
    p[5] = a;
    p = func_003AFDD8(p, 2, 0x10, 0);
    return p + 4;
}
