#include "common.h"

extern s32 D_00744CD8;
void bgm_play(s32);
s32 SHandle_h2p(s32);
void BgmTask_setParam(s32, s32, s32, s32);

/* Starts the music of the loaded costume with its first eight channels turned on and returns its handle. */
s32 costumeBgm_play(void) {
    s32 i;

    bgm_play(D_00744CD8);
    for (i = 0; i < 8; i++)
        BgmTask_setParam(SHandle_h2p(D_00744CD8), 0x4000, i, 0);
    return D_00744CD8;
}
