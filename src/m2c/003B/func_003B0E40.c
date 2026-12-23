#include "common.h"

extern u64 *func_003AFDD8(u64 *p, s32 qwc, s32 b, s64 c);




/* GIF packet: REGLIST tag (NREG 4: PRIM, RGBAQ, XYZ2, XYZ2), sprite with alpha blend */
u64 *func_003B0E40(u64 *p, u64 xyz1, u64 xyz2, u64 rgba) {
    p[2] = (0x11ULL << 58) | 0x8001;
    p[3] = 0x5510;
    p[4] = 0x41;
    p[5] = rgba;
    p[6] = xyz1;
    p[7] = xyz2;
    p = func_003AFDD8(p, 3, 0x10, 0);
    return p + 6;
}
