#include "demo_player.h"

/* Can the demo start? */
s32 func_0027A568(void) {
    DemoStream *stream = D_00649DB0->stream;
    s32 ready = 0;

    if (stream != NULL) {
        ready = stream->state == STREAM_READY;
    }
    return ready & 0xFF;
}
