#include "common.h"

extern s32 D_00746D90[17];
extern s32 D_00746DD8[8];
extern s32 sdpr2_getConfig(s32 *p);
extern s32 sdpr2_registerModule(s32, s32 *);
extern s32 sdpr2Single_play();
extern s32 sdpr2Single_playDefault();
extern s32 sdpr2Single_stop();
extern s32 sdpr2Single_stopAll();
extern s32 sdpr2Single_setPaused();
extern s32 sdpr2Single_setPitch();
extern s32 sdpr2Single_setPitchRatio();
extern s32 sdpr2Single_setAngle();
extern s32 sdpr2Single_setVolume();
extern s32 sdpr2Single_setDirectivity();
extern s32 sdpr2Single_setReverb();
extern s32 sdpr2Single_getSpeakerGains();
extern s32 sdpr2Single_getStatus();
extern s32 sdpr2Single_update();

s32 sdpr2Single_register(void)
{
    D_00746D90[0] = (s32)sdpr2Single_play;
    D_00746D90[1] = (s32)sdpr2Single_playDefault;
    D_00746D90[2] = (s32)sdpr2Single_stop;
    D_00746D90[3] = (s32)sdpr2Single_stopAll;
    D_00746D90[4] = (s32)sdpr2Single_setPaused;
    D_00746D90[5] = (s32)sdpr2Single_setPitch;
    D_00746D90[6] = (s32)sdpr2Single_setPitchRatio;
    D_00746D90[7] = (s32)sdpr2Single_setAngle;
    D_00746D90[8] = (s32)sdpr2Single_setVolume;
    D_00746D90[9] = (s32)sdpr2Single_setDirectivity;
    D_00746D90[10] = (s32)sdpr2Single_setReverb;
    D_00746D90[11] = (s32)sdpr2Single_getSpeakerGains;
    D_00746D90[12] = (s32)sdpr2Single_getStatus;
    D_00746D90[13] = (s32)sdpr2Single_update;
    D_00746D90[14] = 0;
    D_00746D90[15] = 0;
    D_00746D90[16] = 0;
    if (sdpr2_getConfig(D_00746DD8) == -1)
        return sdpr2_getConfig(D_00746DD8);
    return sdpr2_registerModule(1, D_00746D90);
}
