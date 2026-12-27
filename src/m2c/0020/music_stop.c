#include "common.h"

typedef struct { u8 pad[4]; s32 state; u8 pad2[0x28]; s32 h30; u8 b34; } S;
extern u8 preference_disable_bgm;
extern S *D_006477E8;
void bgm_stop(s32, s32);

/* Stops the playing music of the area but keeps it loaded; called when a filmed scene begins. */
void music_stop(void) {
    S *s;
    if (preference_disable_bgm != 0) {
        return;
    }
    s = D_006477E8;
    if (s->state != 1) {
        return;
    }
    if (s->b34 != 0) {
        bgm_stop(s->h30, 0);
        s->b34 = 0;
    }
    D_006477E8->state = 2;
}
