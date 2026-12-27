#include "demo_player.h"

void DemoStream_destruct(DemoStream *stream);
s32 DemoStream_close(DemoStream *stream);
void operator_delete(void *memory);

/* Closes the stream of a demo and deletes it. */
void DemoPlayer_closeStream(DemoPlayer *player) {
    DemoStream *stream;

    if (player->stream != NULL) {
        DemoStream_close(player->stream);
        stream = player->stream;
        if (stream != NULL) {
            DemoStream_destruct(stream);
            operator_delete(stream);
        }
        player->stream = NULL;
    }
}
