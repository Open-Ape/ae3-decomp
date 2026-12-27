#include "common.h"

typedef struct {
    s32 mode, phase;
    u8 pad[0x30];
    s32 handle38, unused, handle40;
} State;
extern u8 preference_disable_bgm;
extern State *D_006477E8;
void bgm_pause(s32);
void bgm_resume(s32);

/* Pauses the song of the genie's dance while the game does not update the genie; outside boss areas the song of the
 * costume goes on instead. */
void music_pauseGenieDance(void)
{
    if (preference_disable_bgm)
        return;
    if (D_006477E8->phase == 6) {
        if (D_006477E8->mode != 1)
            bgm_pause(D_006477E8->handle40);
        if (D_006477E8->mode == 0)
            bgm_resume(D_006477E8->handle38);
        D_006477E8->phase = 7;
    }
}
