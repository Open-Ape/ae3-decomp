#include "common.h"

unsigned func_002BE364(int x, int y)
{
    int a, b;
    if (y < 8) {
        a = 255;
        b = 128;
    } else {
        y -= 8;
        if (y > 8)
            y = 8;
        a = 255 - (255 - x) * y / 8;
        b = 128 - y * 16;
    }
    return b | ((a << 16) | (a << 8)) | 0x80000000;
}
