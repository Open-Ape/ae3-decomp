#include "common.h"

typedef struct {
    s32 state;
    u8 pad[0x9C];
    u64 mask;
} Stream;

s32 ____SetVolCommon(Stream *, s32, s32);

void Sg2ExSt_applyVolumes(Stream *p)
{
    u64 i;
    s32 n;
    if (p->state >= 16) {
        i = 0;
        n = 0;
        for (; i < 48; i++) {
            if (p->mask & (1ULL << (s32)i))
                ____SetVolCommon(p, (s32)i, n++);
        }
    }
}
