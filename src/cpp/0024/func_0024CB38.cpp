#include "demo_stream.h"

extern "C" {
extern s32 Sg2ExStAdpcmPlay(AudioWork *);
extern void func_003F7590(AudioWork *, s32);
extern void func_003F7150(AudioWork *, s32);

/* Starts a stream that is ready. */
s32 func_0024CB38(DemoStream *s)
{
    if (s->state != STREAM_READY)
        return 0;
    if (!s->hasAudio)
        return 0;
    if (Sg2ExStAdpcmPlay(s->audioWork) == 0) {
        func_003F7590(s->audioWork, 100);
        func_003F7150(s->audioWork, (s32)(s->volume * 100.0f));
#ifndef VERSION_SCPS_15096
        s->scaledTime = 0;
#endif
        s->time = 0;
        s->state = s->startPosition ? STREAM_STARTING : STREAM_PLAYING;
        return 1;
    } else {
        return 0;
    }
}
}
