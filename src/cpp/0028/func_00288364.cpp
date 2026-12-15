/* Static initialisation of this unit's globals (the compiler's (initialize, priority) entry): three matrices,
 * 128 0x90-byte entries and 64 0x50-byte entries whose matrix sits at +0x10. */
#include "common.h"

struct Mtx {
    u8 data[0x40];
};

struct Big {
    u8 data[0x90];
};

struct Small {
    u8 pad0[0x10];
    Mtx m;
};

extern "C" {
extern Mtx D_0064AE20;
extern Mtx D_0064AE60;
extern Mtx D_0064AEA0;
extern Big D_0064AEF0[128];
extern Small D_0064F700[64];
void func_00441F40(Mtx *m);
void func_0051FD50(Big *b);
void func_00288364(s32 init, s32 prio);
}

void func_00288364(s32 init, s32 prio)
{
    if (((prio ^ 0xFFFF) | (init ^ 1)) == 0) {
        func_00441F40(&D_0064AE20);
        func_00441F40(&D_0064AE60);
        func_00441F40(&D_0064AEA0);
        Big *p = D_0064AEF0;
        for (s32 n = 127; n != -1; n--) {
            func_0051FD50(p);
            p++;
        }
    }
    if (((prio ^ 0xFFFF) | (init ^ 1)) == 0) {
        Small *q = D_0064F700;
        for (s32 n = 63; n != -1; n--) {
            func_00441F40(&q->m);
            q++;
        }
    }
}
