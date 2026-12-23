#include "demo_player.h"

s32 func_0024CBD8(DemoStream *stream);
s32 func_0024CB38(DemoStream *stream);

/* Halts the stream of a demo or lets it play on. */
void func_0051A33C(DemoPlayer *player, u8 halt)
{
    DemoStream *stream = player->stream;
    if (stream) {
        if (halt)
            func_0024CBD8(stream);
        else
            func_0024CB38(stream);
    }
}
