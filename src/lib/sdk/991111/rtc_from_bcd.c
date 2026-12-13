#include "common.h"

/* A packed decimal byte equals its binary value plus six for each ten. */
u8 func_003C4DE0(u8 bcd)
{
    unsigned tens = bcd >> 4;
    int correction;
    __asm__("mult %1,%2" : "=l"(correction) : "r"(tens), "r"(6) : "hi");
    return bcd - correction;
}
