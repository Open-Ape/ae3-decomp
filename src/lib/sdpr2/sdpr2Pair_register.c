#include "common.h"

extern s32 sdpr2Pair_play();
extern s32 sdpr2Pair_playDefault();
extern s32 sdpr2Pair_stop();
extern s32 sdpr2Pair_stopAll();
extern s32 sdpr2Pair_setPaused();
extern s32 sdpr2Pair_setPitch();
extern s32 sdpr2Pair_setPitchRatio();
extern s32 sdpr2Pair_setAngle();
extern s32 sdpr2Pair_setVolume();
extern s32 sdpr2Pair_setDirectivity();
extern s32 sdpr2Pair_setReverb();
extern s32 sdpr2Pair_getSpeakerGains();
extern s32 sdpr2Pair_getStatus();
extern s32 sdpr2Pair_update();
extern s32 sdpr2_getConfig(void *p);
extern s32 sdpr2_registerModule(s32, void *);

typedef struct {
    s32 (*f[14])();
    s32 unk38;
    s32 unk3C;
    s32 unk40;
} SdPr2Driver;

extern SdPr2Driver D_00746D28;
extern s32 D_00746D70[];

s32 sdpr2Pair_register(void)
{
    D_00746D28.f[0] = sdpr2Pair_play;
    D_00746D28.f[1] = sdpr2Pair_playDefault;
    D_00746D28.f[2] = sdpr2Pair_stop;
    D_00746D28.f[3] = sdpr2Pair_stopAll;
    D_00746D28.f[4] = sdpr2Pair_setPaused;
    D_00746D28.f[5] = sdpr2Pair_setPitch;
    D_00746D28.f[6] = sdpr2Pair_setPitchRatio;
    D_00746D28.f[7] = sdpr2Pair_setAngle;
    D_00746D28.f[8] = sdpr2Pair_setVolume;
    D_00746D28.f[9] = sdpr2Pair_setDirectivity;
    D_00746D28.f[10] = sdpr2Pair_setReverb;
    D_00746D28.f[11] = sdpr2Pair_getSpeakerGains;
    D_00746D28.f[12] = sdpr2Pair_getStatus;
    D_00746D28.f[13] = sdpr2Pair_update;
    D_00746D28.unk38 = 0;
    D_00746D28.unk3C = 0;
    D_00746D28.unk40 = 0;
    if (sdpr2_getConfig(D_00746D70) == -1)
        return sdpr2_getConfig(D_00746D70);
    return sdpr2_registerModule(0, &D_00746D28);
}
