#include "common.h"
#include "m2c_macros.h"

M2C_UNK SoundStream_pause(s32);
extern M2C_UNK **D_006477E8;

/* Pauses the streamed song, if there is one; called while a boss fight is paused. */
void music_pauseStream(void) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(D_006477E8, s32 *, 0x48);
    if (temp_t7 >= 0) {
        SoundStream_pause(temp_t7);
    }
}
