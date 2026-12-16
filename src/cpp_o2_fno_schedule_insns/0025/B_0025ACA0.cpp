/* matching device: compile with -fno-schedule-insns to retain retail instruction order. */
#include "common.h"

struct B_0025ACA0 {
    void *vt;
    u8 pad4[0xC];
    u128 q10;
    s32 f20, f24, f28;
    void *f2C;
    s32 f30, f34, f38;
    void *f3C;
    s32 f40, f44;
    u8 pad48[0x1C];
    s32 a64[1];
    u8 pad68[0xFC];
    s32 a164[1];
    u8 pad168[0xFC];
    s32 f264;
    u8 pad268[0xBC];
    s32 f324, f328;
    B_0025ACA0();
};
extern char D_006AF420[];

B_0025ACA0::B_0025ACA0() {
    B_0025ACA0 *p = this;
    /* matching device: keep the initial slot index in t7. */
    register s32 i asm("t7");
    p->f44 = 0;
    p->f40 = 0;
    p->vt = D_006AF420;
    /* matching device: retain the zero index of the first slot. */
    i = 0;
    asm("" : "+r"(i));
    p->f328 = -1;
    p->q10 = 0;
    p->f264 = -1;
    p->f30 = 0;
    {
        p->a164[i] = 0;
        p->a64[i] = 0;
    }
    p->f34 = 0;
    p->f38 = 0;
    p->f3C = p;
    p->f20 = 0;
    p->f24 = 0;
    p->f28 = 0;
    p->f2C = p;
    p->f324 = -1;
}
