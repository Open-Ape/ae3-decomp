#include "common.h"

u64 func_003B1248(s32 x, s32 y, s32 z);
u64 *func_003B0E40(u64 *pkt, u64 a, u64 b, u64 color);
extern s32 D_00649DC4;

u64 *func_0015C3F4(u64 *pkt, s32 x, s32 y, s32 w, s32 h, u64 color) {
    s32 sy;
    s32 sx;

    sx = x + 0x700;
    sy = 0x800 - D_00649DC4 / 2;
    sy += y;
    pkt = func_003B0E40(pkt, func_003B1248(sx << 4, sy << 4, -15), func_003B1248((sx + w) << 4, sy << 4, -15), color);
    pkt = func_003B0E40(pkt, func_003B1248((sx + w) << 4, sy << 4, -15), func_003B1248((sx + w) << 4, (sy + h) << 4, -15), color);
    pkt = func_003B0E40(pkt, func_003B1248(sx << 4, (sy + h) << 4, -15), func_003B1248((sx + w) << 4, (sy + h) << 4, -15), color);
    return func_003B0E40(pkt, func_003B1248(sx << 4, sy << 4, -15), func_003B1248(sx << 4, (sy + h) << 4, -15), color);
}
