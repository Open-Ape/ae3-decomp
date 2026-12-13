#include "common.h"

int func_005212E0(unsigned type, int w, int h)
{
    switch (type) {
    case 0:
    case 1:
        return ((w + 63) / 64) * ((h + 31) / 32);
    case 2:
        return ((w + 63) / 64) * ((h + 63) / 64);
    case 19:
        return ((w + 127) / 128) * ((h + 63) / 64);
    case 20:
        return ((w + 127) / 128) * ((h + 127) / 128);
    default:
        return 0;
    }
}
