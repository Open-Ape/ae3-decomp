#include "common.h"

extern s32 D_00697F3C;
extern s32 D_007151C8;
extern s32 D_007151D0;
extern s32 D_007151E0;
extern "C" s32 costumeBgm_forgetName(...);
extern "C" s32 SoundBdLoader_request(s32, s32 *, s32, s32 *, s32 *, s32);

/* Requests the music for a cleared stage; it goes over the song of the costume in sound memory, whose name is
 * therefore forgotten. */
extern "C" void SoundBdLoader_requestClearMusic(s32 arg0) {
    costumeBgm_forgetName();
    SoundBdLoader_request(arg0, &D_007151D0, D_00697F3C, &D_007151E0, &D_007151C8, 5);
}
