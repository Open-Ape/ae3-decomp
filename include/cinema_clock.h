#ifndef CINEMA_CLOCK_H
#define CINEMA_CLOCK_H

/* The clock of the cinema mode: the frame of the scene that is shown. A scene has 60 frames in a second. */

#include "common.h"

typedef struct {
    int unk0;
    f32 seconds;  /* the time at the end of the frame */
    int unk8;
    int frames;   /* the length of the scene */
    int frame;
    int unk14;
#ifndef VERSION_SCPS_15096
    /* The frame with a fraction. FilmList_stepPlayback needs it for a screen with 50 pictures in a second, which the Japanese
       version does not know. */
    f32 position;
#endif
} CinemaClock;

#ifdef __cplusplus
extern "C" {
#endif
extern CinemaClock *D_006A59F8;
#ifdef __cplusplus
}
#endif

/* Shows a frame of the scene. */
static inline void set_clock(int frame) {
    CinemaClock *clock = D_006A59F8;
    clock->frame = frame;
    clock->seconds = (frame + 1) * 0.016666666f;
#ifndef VERSION_SCPS_15096
    clock->position = frame;
#endif
}

#endif
