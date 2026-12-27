#include "demo_stream.h"

extern "C" {
extern s32 Sg2ExStAdpcmPlay(AudioWork *);
extern void Sg2ExSt_setSpeedPercent(AudioWork *, s32);
extern void Sg2ExSt_setVolume(AudioWork *, s32);

/* Starts a stream that is loaded, or one that was halted, from time 0; returns 0 if it was not ready. */
/* Starts a stream that is ready. */
s32 DemoStream_play(DemoStream *s)
{
    if (s->state != STREAM_READY)
        return 0;
    if (!s->hasAudio)
        return 0;
    if (Sg2ExStAdpcmPlay(s->audioWork) == 0) {
        Sg2ExSt_setSpeedPercent(s->audioWork, 100);
        Sg2ExSt_setVolume(s->audioWork, (s32)(s->volume * 100.0f));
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
