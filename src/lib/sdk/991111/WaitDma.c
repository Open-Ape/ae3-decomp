#include "common.h"

extern char D_007288B8[];
s32 func_004387C8(char *, ...);
s32 sceDmaPause(volatile u32 *);

void WaitDma(volatile u32 *chcr)
{
    s32 n = 0x1000000;
    while (*chcr & 0x100) {
        if (--n < 0) {
            func_004387C8(D_007288B8);
            sceDmaPause(chcr);
        }
    }
}

void WatchDma(volatile u32 *channel, u32 end, int timeout)
{
    int remaining = timeout ? timeout : 0x1000000;
    /* MADR is four words past the channel control register. */
    while (channel[4] < end) {
        if (--remaining < 0) {
            func_004387C8(D_007288B8);
            sceDmaPause(channel);
        }
    }
}
