#include "common.h"

typedef struct {
    s32 state;
    u8 pad4[0x3C];
    s32 left_max[8];
    s32 right_max[8];
    u8 pad80[0x20];
    u64 mask;
    u8 padA8[0x1A4];
    s32 volume[8][2];
} Stream;

s32 ____SetVolCommon(Stream *, s32, s32);

/* Sets the volume of one channel from left and right levels of 0 to 127. The channel's voice is the one at that
   position among the voices in the stream's mask. */
s32 Sg2ExSt_setChannelVolumeScaled(Stream *p, s32 channel, s32 left, s32 right)
{
    u64 i;
    s32 slot;
    f32 level;

    /* matching device: one variable holds the level before and after scaling, for both sides. */
    level = left;
    level = 8191.0f / p->left_max[channel] * level * (1.0f / 127.0f);
    p->volume[channel][0] = level;
    level = right;
    level = 8191.0f / p->right_max[channel] * level * (1.0f / 127.0f);
    p->volume[channel][1] = level;
    if (p->state < 16)
        return -1;
    /* matching device: the argument itself is counted down, and the slot is copied after the state check. */
    slot = channel;
    for (i = 0; i < 48; i++) {
        if (p->mask & (1ULL << (s32)i)) {
            if (--channel < 0) {
                ____SetVolCommon(p, (s32)i, slot);
                return 0;
            }
        }
    }
    return -1;
}
