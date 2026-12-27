#include "demo_stream.h"

s32 Sg2ExSt_setVolume(struct AudioWork *work, s32 percent);

/* Sets the volume of the sound, 0 to 1. */
void DemoStream_setVolume(DemoStream *stream, f32 volume) {
    stream->volume = volume;
    if (stream->state == STREAM_PLAYING) {
        Sg2ExSt_setVolume(stream->audioWork, (s32) (volume * 100.0f));
    }
}
