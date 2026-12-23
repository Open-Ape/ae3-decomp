#include "common.h"

typedef struct {
    volatile u32 chcr;
} sceDmaChan;

int DIntr(void);
int EIntr(void);

#define D_CTRL    ((volatile u32 *)0x1000E000)
#define D_ENABLER ((volatile u32 *)0x1000F520)
#define D_ENABLEW ((volatile u32 *)0x1000F590)

u32 sceDmaPause(sceDmaChan *d)
{
    int intr;
    u32 enabler;
    u32 chcr;
    u32 ctrl;

    intr = DIntr();
    enabler = *D_ENABLER;
    if (!(enabler & 0x10000)) {
        *D_ENABLEW = enabler | 0x10000;
    }
    ctrl = *D_CTRL;
    chcr = d->chcr;
    d->chcr = chcr & ~0x100;
    *D_ENABLEW = enabler;
    if (intr) {
        EIntr();
    }
    return chcr;
}
