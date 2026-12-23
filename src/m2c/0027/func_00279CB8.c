#include "demo_player.h"

void func_0024BBE4(DemoStream *stream);
s32 func_0024BFF8(DemoStream *stream);
void func_0041A3B0(void *memory);

/* Closes the stream of a demo and deletes it. */
void func_00279CB8(DemoPlayer *player) {
    DemoStream *stream;

    if (player->stream != NULL) {
        func_0024BFF8(player->stream);
        stream = player->stream;
        if (stream != NULL) {
            func_0024BBE4(stream);
            func_0041A3B0(stream);
        }
        player->stream = NULL;
    }
}
