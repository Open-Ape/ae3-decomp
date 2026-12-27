#include "common.h"
#include "game/sound/StreamTagHandler.h"

/* Ends the music or speech that the text has started, if there is any. */
void StreamTagHandler_stop(StreamTagHandler *self) {
    if (self->active != 0) {
        SoundStream_stop((u32)self->a30, 1);
        SoundStream_close((u32)self->a30);
        self->active = 0U;
    }
}
