#include "common.h"

/* matching device: the last word is declared with 32 bits here; the definition takes 64 and uses the low half. */
u64 *func_003AFD98(u64 *p, s32 a, s32 b, s64 c, u32 d, s32 e);

u64 *func_003AFDD8(u64 *p, u16 a, u8 b, s64 c) {
    return func_003AFD98(p, a, b, c, 0x11000000, a | 0x50000000);
}
