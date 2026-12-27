#include "demo_player.h"

/* Tells whether the stream has loaded enough for the demo to start; the scene or event asks in each frame while it
 * waits. */
/* Can the demo start? */
s32 realTimeDemo_isReady(void) {
    DemoStream *stream = D_00649DB0->stream;
    s32 ready = 0;

    if (stream != NULL) {
        ready = stream->state == STREAM_READY;
    }
    return ready & 0xFF;
}
