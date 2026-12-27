#include "common.h"

extern s32 sdpr2Pair_play(s32, s32, s32, s32, s32, s32);

s32 sdpr2Pair_playDefault(s32 a0, s32 a1, s32 a2)
{
    return sdpr2Pair_play(a0, a1, a2, 0x80, 0, 0x80);
}
