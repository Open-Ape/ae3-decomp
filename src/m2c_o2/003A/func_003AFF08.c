#include "common.h"

s32 func_003AFE58(s32, u64, u64);

s32 func_003AFF08(s32 a0, s32 a1)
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
    return func_003AFE58(a0, 0x42, fmt);
}
