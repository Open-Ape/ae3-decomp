#include "common.h"

extern s32 D_00649DC4;
u64 func_003B1248(s32 x, s32 y, s32 z);
u64 *func_003B0A48(u64 *p, u64 xyz1, u64 xyz2, u64 rgba);
u64 *func_003B0E40(u64 *p, u64 xyz1, u64 xyz2, u64 rgba);

u64 *func_0015C224(u64 *p, s32 x, s32 y, s32 w, s32 h, u64 fill, u64 line) {
    s32 sy;

    x += 0x700;
    sy = 0x800 - D_00649DC4 / 2;
    sy += y;
    p = func_003B0A48(p, func_003B1248(x << 4, sy << 4, -15), func_003B1248((x + w) << 4, (sy + h) << 4, -15), fill);
    p = func_003B0E40(p, func_003B1248(x << 4, sy << 4, -15), func_003B1248((x + w) << 4, sy << 4, -15), line);
    p = func_003B0E40(p, func_003B1248((x + w) << 4, sy << 4, -15), func_003B1248((x + w) << 4, (sy + h) << 4, -15), line);
    p = func_003B0E40(p, func_003B1248(x << 4, (sy + h) << 4, -15), func_003B1248((x + w) << 4, (sy + h) << 4, -15), line);
    return func_003B0E40(p, func_003B1248(x << 4, sy << 4, -15), func_003B1248(x << 4, (sy + h) << 4, -15), line);
}
