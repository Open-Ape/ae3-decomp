#include "common.h"

typedef struct {
    u8 pad[4];
    u8 count;
} Cfg_002B5588;

typedef struct {
    Cfg_002B5588 *cfg;
    u8 pad[0x18];
    u8 enabled;
} S_002B5588;

void func_002B5588(S_002B5588 *p)
{
    if (p->enabled) {
        s32 n = p->cfg->count;
        for (;;) {
            __asm__ volatile("nop\n\tnop\n\tnop\n\tnop\n\tnop");
            if (n == 0) {
                break;
            }
            n--;
        }
    }
}
