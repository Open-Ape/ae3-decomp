/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"

typedef struct {
    u128 m0, m10, m20, m30, m40, m50, m60, m70;
    f32 f80, f84;
} G_0020A4E0;
typedef struct {
    u128 m0, m10;
    u8 pad20[0x80 - 0x20];
    u128 m80, m90, mA0, mB0, mC0, mD0;
    u8 padE0[0x2F0 - 0xE0];
    f32 f2F0, f2F4;
} Src_0020A4E0;

extern G_0020A4E0 D_0073B3E0;
extern u128 D_0073B400;
extern u128 D_0073B420;
extern u128 D_0073B440;
extern void stageIntro_countRequest(void);

/* Keeps the settings of a "DemoLauncher" with the flag "intro" for the start of the stage; no object is made for it. */
void stageIntro_setSettings(Src_0020A4E0 *s)
{
    D_0073B3E0.m0 = s->m0;
    D_0073B3E0.f80 = s->f2F0;
    D_0073B3E0.m10 = s->m10;
    D_0073B3E0.f84 = s->f2F4;
    {
        /* matching device: keep the store value in t6 until the address is ready. */
        register __typeof__(D_0073B400) value asm("t6") = s->m80;
        D_0073B400 = value;
    }
    D_0073B3E0.m30 = s->m90;
    D_0073B420 = s->mA0;
    D_0073B3E0.m50 = s->mB0;
    D_0073B440 = s->mC0;
    D_0073B3E0.m70 = s->mD0;
    stageIntro_countRequest();
}
