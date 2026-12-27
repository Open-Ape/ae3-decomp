#include "common.h"

typedef struct {
    s32 state;
    s32 reserved, flags;
    u8 pad[0x94];
    u64 mask;
    u8 padA8[0x1A4];
    s32 volume[8][2];
} Stream;

s32 ____SetVolCommon(Stream *, s32, s32);

s32 Sg2ExSt_setVolume(Stream *p, s32 value)
{
    s32 result = -1;
    u64 i;
    s32 n;
    for (i = 0; i < 8; i++) {
        p->volume[i][1] = value;
        p->volume[i][0] = value;
    }
    if (p->state < 16)
        return -1;
    {
        i = 0;
        n = 0;
        for (; i < 48; i++) {
            if (p->mask & (1ULL << (s32)i)) {
                ____SetVolCommon(p, (s32)i, n);
                n++;
                result = 0;
            }
        }
    }
    return result;
}
