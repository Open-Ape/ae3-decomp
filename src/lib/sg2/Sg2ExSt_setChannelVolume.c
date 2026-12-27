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

/* Sets both volumes of one channel and applies them to the hardware voice that plays it.
 * The voice is the bit numbered `channel` among the set bits of the mask. */
s32 Sg2ExSt_setChannelVolume(Stream *p, s32 channel, s32 left, s32 right)
{
    s32 index;
    u64 voice;

    p->volume[channel][0] = left;
    p->volume[channel][1] = right;
    if (p->state < 16)
        return -1;
    index = channel;
    for (voice = 0; voice < 48; voice++) {
        if (p->mask & (1ULL << (s32)voice)) {
            if (--channel < 0) {
                ____SetVolCommon(p, (s32)voice, index);
                return 0;
            }
        }
    }
    return -1;
}
