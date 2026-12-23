#include "demo_player.h"

/* Is the demo over? */
s32 func_0027A62C(void)
{
    DemoStream *stream = D_00649DB0->stream;
    s32 ended;

    if (stream != NULL) {
        ended = stream->state == STREAM_ENDED;
    } else {
        ended = 1;
    }
    return ended & 0xFF;
}
