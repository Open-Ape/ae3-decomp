#include "demo_stream.h"

s32 func_003F7150(struct AudioWork *work, s32 percent);

/* Sets the volume of the sound, 0 to 1. */
void func_0024CCBC(DemoStream *stream, f32 volume) {
    stream->volume = volume;
    if (stream->state == STREAM_PLAYING) {
        func_003F7150(stream->audioWork, (s32) (volume * 100.0f));
    }
}
