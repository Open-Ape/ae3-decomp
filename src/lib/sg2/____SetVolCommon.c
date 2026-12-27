#include "common.h"

typedef struct {
    s32 state;
    u8 pad4[0x28];
    s32 format;
    u8 pad30[0x10];
    s32 left_max[8];
    s32 right_max[8];
    u8 pad80[0x1CC];
    s32 volume[8][2];
} Stream;

/* Output mode, set by Sg2ExSt_setOutputMode: 0 and 2 play both channels at the louder volume.
   matching device: volatile here only; retail reads it again for each of the three tests. */
volatile s32 D_0072C60C;

void sg2_debugPrint(const char *file, s32 line, const char *func, const char *fmt, ...);
s32 Sg2StreamVoice_setVolume(u64 mask, u32 left, s32 right);

s32 ____SetVolCommon(Stream *p, s32 voice, s32 slot)
{
    s32 left = p->left_max[slot] * p->volume[slot][0] / 100;
    s32 right = p->right_max[slot] * p->volume[slot][1] / 100;

    if (left > 0x3FFF)
        left = 0x3FFF;
    if (right > 0x3FFF)
        right = 0x3FFF;
    if (D_0072C60C == 0 || D_0072C60C == 2) {
        if (left > right)
            right = left;
        else
            left = right;
        if ((D_0072C60C & 2) && p->format == 0x20000) {
            left /= 2;
            right /= 2;
        }
    }
    sg2_debugPrint("sg2exst.c", 0x20C, "____SetVolCommon", "slot:%d vl:%d vr:%d\n", voice, left, right);
    return Sg2StreamVoice_setVolume(1ULL << voice, left, right);
}
