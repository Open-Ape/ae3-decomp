#ifndef DEMO_PLAYER_H
#define DEMO_PLAYER_H

/* DemoPlayer: shows one scene ("demo"), for C and C++: its stream (demo_stream.h), the camera, the subtitles and the
   fading. There is one at a time, D_00649DB0. DemoPlayer_construct constructs it, DemoPlayer_load loads the scene,
   realTimeDemo_start starts it and realTimeDemo_update moves it on. The names are inferred from these functions. */

#include "demo_stream.h"

struct DemoCamera;

#ifdef __cplusplus
typedef bool DemoFlag;
#else
typedef _Bool DemoFlag;
#endif

typedef struct DemoPlayer {
    DemoStream *stream;
    struct DemoCamera *previousCamera, *camera;
    f32 unk0C;          /* set by realTimeDemo_setUnusedFloat and read by realTimeDemo_getUnusedFloat */
    s32 start;          /* number of the picture in which the scene has begun */
    s32 length;         /* the duration of the stream */
    DemoFlag fading;    /* the picture gets dark before the end */
    DemoFlag started;   /* music_start has been called, or must not be */
    s32 vibrationFrame; /* only the Japanese version uses it */
    char *name, *path;  /* strings of the C++ library: the name of the scene and the path of its data */
    u8 pad28[8];
    u8 subtitles[0x50]; /* the object that Subtitles_construct constructs; Subtitles_setTime shows the line for a time */
    s128 unk80;
} DemoPlayer;

#ifdef __cplusplus
extern "C" {
#endif
extern DemoPlayer *D_00649DB0;
#ifdef __cplusplus
}
#endif

#endif
