#include "common.h"

#define REG32(a) (*(volatile u32 *)(a))
#define D4_CHCR REG32(0x1000b400)
#define D3_CHCR REG32(0x1000b000)

int DIntr(void);
int enableInterrupts(void) __asm__("func_0043FBF0");

#define D_ENABLER REG32(0x1000f520)
#define D_ENABLEW REG32(0x1000f590)

void setD3_CHCR(u32 control)
{
    int enabled = DIntr();
    D_ENABLEW = D_ENABLER | 0x10000;
    D3_CHCR = control;
    D_ENABLEW = D_ENABLER & ~0x10000;
    if (enabled)
        enableInterrupts();
}

void func_00412590(u32 control)
{
    int enabled = DIntr();
    D_ENABLEW = D_ENABLER | 0x10000;
    D4_CHCR = control;
    D_ENABLEW = D_ENABLER & ~0x10000;
    if (enabled)
        enableInterrupts();
}
