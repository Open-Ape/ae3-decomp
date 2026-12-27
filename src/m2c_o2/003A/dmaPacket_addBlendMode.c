#include "common.h"

s32 dmaPacket_addGsRegister(s32, u64, u64);

/* Appends the blending equation for a mode number: 0x10 mixes by alpha, 0x11 adds, 0x12 subtracts, 0x20 to 0x22 use
 * the alpha of the picture; 0 changes nothing. */
s32 dmaPacket_addBlendMode(s32 a0, s32 a1)
{
    u64 fmt = 0;

    if (a1 == 0) {
        return a0;
    }
    switch (a1) {
    case 0:
        break;
    case 1:
        fmt = 0x40;
        break;
    case 2:
        fmt = 0;
        break;
    case 0x10:
        fmt = 0x44;
        break;
    case 0x11:
        fmt = 0x48;
        break;
    case 0x12:
        fmt = 0x42;
        break;
    case 0x20:
        fmt = 0x54;
        break;
    case 0x21:
        fmt = 0x58;
        break;
    case 0x22:
        fmt = 0x52;
        break;
    case 0x23:
        break;
    }
    return dmaPacket_addGsRegister(a0, 0x42, fmt);
}
