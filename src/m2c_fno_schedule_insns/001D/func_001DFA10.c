/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"

typedef struct { u8 pad[0x14]; u32 *b; u32 *e; } G;
extern G *D_0063F8E0;
void func_001DF98C(s32, u16 *, u16 *);

u32 func_001DFA10(s32 c) {
    u16 ch = c;
    u32 *it = D_0063F8E0->b;
    u16 r[2];
loop:
    if (it != D_0063F8E0->e) {
        goto body;
    }
    /* matching device: keep the surrounding instructions in order. */
    __asm__ volatile("" ::: "memory");
    return 0;
body:
    r[0] = 0;
    r[1] = 0;
    func_001DF98C(*it, &r[0], &r[1]);
    if (ch < r[0]) {
        it++;
        goto loop;
    }

    if (ch <= r[1]) return *it;
    it++;
    goto loop;
}
