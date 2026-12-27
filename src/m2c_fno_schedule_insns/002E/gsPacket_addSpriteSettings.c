/* matching device: -fno-schedule-insns preserves the retail instruction order. */
#include "common.h"

extern u64 D_00700FC0;
extern u64 D_00700FC8;

/* Appends what all screen copies share: textured, blended rectangles with smooth filtering; used before blur and glow
 * are drawn. */
u64 *gsPacket_addSpriteSettings(u64 *p)
{
    {
        u64 id = 1;
        u64 qwc = 6;
        p[0] = (id << 28) | qwc;
    }
    {
        u64 direct = 0x50000006;
        u64 flush = 0x11000000;
        p[1] = (direct << 32) | flush;
    }
    p += 2;
    u64 *end = p + 12;
    p[0] = ((u64)1 << 60) | 0x8005;
    p[1] = 0xE;
    p[2] = 0;
    p[3] = 0x3F;
    p[5] = 8;
    p[9] = 0;
    p[4] = D_00700FC0;
    p[7] = 1;
    p[6] = D_00700FC8;
    p[8] = 0x156;
    p[11] = 0x14;
    p[10] = ((u64)1 << 48) | 0x261;
    return end;
}
