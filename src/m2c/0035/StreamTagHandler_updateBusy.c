#include "common.h"
#include "m2c_macros.h"
#include "game/sound/StreamTagHandler.h"

M2C_UNK TagHandler_setBusy(void *, s32);
s32 SoundStream_isPlaying(s32, M2C_UNK);

/* Tells the text whether the stream it has started still plays, so that the text can wait for the end. */
void StreamTagHandler_updateBusy(StreamTagHandler *self) {
    s32 var_a1;

    var_a1 = 0;
    if (self->active != 0) {
        var_a1 = SoundStream_isPlaying(self->a30, 0) != 0;
    }
    TagHandler_setBusy(self, var_a1);
}
