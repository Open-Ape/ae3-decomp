#include "common.h"

extern s32 D_006A4398[];

s32 boss_Missile_006A4358_getStateName(s32 arg0, s32 arg1) {
    if (arg1 > 0) {
        goto block_2;
    }
    return D_006A4398[arg1];
block_2:
    return 0;
}
