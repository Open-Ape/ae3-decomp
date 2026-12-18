#include "common.h"

s32 func_003C4608(f32 *lo, f32 *hi, f32 slope, f32 b);

/* matching device: -O2 shares the exit for all six clipping planes. */
s32 func_003C46C0(const f32 *point, const f32 *delta, const f32 *extent, f32 *lo, f32 *hi)
{
    s32 flags, enter;
    s32 leave;
    s32 result;

    flags = func_003C4608(lo, hi, -delta[0], point[0] - extent[0]);
    if (!flags)
        return 0;
    enter = 0;
    if (flags & 1)
        enter = 1;
    leave = flags & 0x10;

    flags = func_003C4608(lo, hi, delta[0], -point[0] - extent[0]);
    if (!flags)
        return 0;
    if (flags & 1)
        enter = 2;
    if (flags & 0x10)
        leave = 0x20;

    flags = func_003C4608(lo, hi, -delta[1], point[1] - extent[1]);
    if (!flags)
        return 0;
    if (flags & 1)
        enter = 3;
    if (flags & 0x10)
        leave = 0x30;

    flags = func_003C4608(lo, hi, delta[1], -point[1] - extent[1]);
    if (!flags)
        return 0;
    if (flags & 1)
        enter = 4;
    if (flags & 0x10)
        leave = 0x40;

    flags = func_003C4608(lo, hi, -delta[2], point[2] - extent[2]);
    if (!flags)
        return 0;
    if (flags & 1)
        enter = 5;
    if (flags & 0x10)
        leave = 0x50;

    flags = func_003C4608(lo, hi, delta[2], -point[2] - extent[2]);
    if (!flags)
        return 0;
    if (flags & 1)
        enter = 6;
    if (flags & 0x10)
        leave = 0x60;
    result = enter | leave | 0x100;
    return result;
}
