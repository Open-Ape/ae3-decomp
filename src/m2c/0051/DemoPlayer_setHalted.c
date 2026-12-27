#include "demo_player.h"

s32 DemoStream_halt(DemoStream *stream);
s32 DemoStream_play(DemoStream *stream);

/* Halts the stream of a demo or lets it play on. */
void DemoPlayer_setHalted(DemoPlayer *player, u8 halt)
{
    DemoStream *stream = player->stream;
    if (stream) {
        if (halt)
            DemoStream_halt(stream);
        else
            DemoStream_play(stream);
    }
}
