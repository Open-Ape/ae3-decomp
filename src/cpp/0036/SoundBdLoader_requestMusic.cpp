#include "common.h"

extern s32 D_006981D0;
extern s32 D_007151B8;
extern "C" s32 bgm_getAreaMusicName(...);
extern "C" s32 SpuCache_getAddress__0036A2D8(s32) __asm__("SpuCache_getAddress");
extern "C" s32 SoundBdLoader_request__0036A2D8(s32, s32, s32, void *, void *, s32) __asm__("SoundBdLoader_request");
extern s32 D_007151C8;

/* Requests the samples of a piece of music for the region of the area music; the music viewer restores them this way. */
extern "C" s32 SoundBdLoader_requestMusic(s32 arg0, s32 arg1) {
    s32 var_16;

    var_16 = arg1;
    if (arg1 == 0) {
        var_16 = bgm_getAreaMusicName();
    }
    return SoundBdLoader_request__0036A2D8(arg0, var_16, SpuCache_getAddress__0036A2D8(D_006981D0), &D_007151B8, &D_007151C8, 0);
}
