#include "demo_stream.h"

/* Halts a stream that is playing: it can start again. */
s32 DemoStream_halt(DemoStream *stream) {
    s32 halted = 0;

    if (stream->state == STREAM_PLAYING) {
        halted = 1;
        stream->state = STREAM_READY;
    }
    return halted;
}
