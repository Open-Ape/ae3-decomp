#include "demo_player.h"

/* Tells whether the demo has played to its end; also true after its stream has been closed. */
/* Is the demo over? */
s32 realTimeDemo_isOver(void)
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
