#include "common.h"

void func_0036F3C0();           /* static */

#ifdef VERSION_SCPS_15096
s32 func_0036F2DC(u32 *);

/* A second copy of the seeding in func_0036F3C0; the caller gives the seed. */
static inline void fill(u32 *p) {
    s32 i;
    for (i = 1; i < 624; i++, p++) {
        *p = 1812433253 * (p[-1] ^ (p[-1] >> 30)) + i;
    }
}

void func_0036F380(u32 *mt, u32 seed) {
    s32 i;
    mt[0] = seed;
    fill(mt + 1);
    mt[624] = 0;
    for (i = 0; i < 624; i++) {
        func_0036F2DC(mt);
    }
}
#else
void func_0036F380(s32 arg0) {
    func_0036F3C0(arg0, 0x1571);
    return;
}
#endif
