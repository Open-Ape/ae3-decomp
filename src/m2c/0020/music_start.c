#include "common.h"

typedef struct { u8 pad[4]; s32 state; u8 pad2[0x28]; s32 h30; u8 b34; } S;
extern u8 preference_disable_bgm;
extern S *D_006477E8;
void bgm_play(s32);

/* Starts the song of the area if it is loaded but silent, for example when the stage begins or an opening demo is over. */
void music_start(void) {
    S *s;
    if (preference_disable_bgm != 0) {
        return;
    }
    s = D_006477E8;
    if (s->state != 2) {
        return;
    }
    if (s->b34 == 0) {
        bgm_play(s->h30);
        s->b34 = 1;
    }
    D_006477E8->state = 1;
}
