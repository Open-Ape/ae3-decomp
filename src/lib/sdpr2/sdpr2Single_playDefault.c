#include "common.h"

s32 sdpr2Single_play(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);

s32 sdpr2Single_playDefault(s32 arg0, s32 arg1, s32 arg2) {
    return sdpr2Single_play(arg0, arg1, arg2, 0x80, 0, 0x80);
}
