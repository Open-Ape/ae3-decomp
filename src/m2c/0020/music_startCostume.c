#include "common.h"

/* The two tests and the stores at 4, 0x38 and 0x3C suggest a state transition. */
typedef struct {
    s32 mode;
    s32 state;
    u8 pad08[0x28];
    s32 handle;
    u8 pad34[4];
    s32 result;
    u8 notified;
} State;

extern const u8 preference_disable_bgm;
extern State *D_006477E8;
extern s32 D_006981D0;
s32 player_isMagician(void);
s32 music_fadeTo(f32, f32);
void bgm_pause(s32);
s32 costumeBgm_play(void);
s32 SpuCache_requestExchange(s32);

/* Pauses the song of the area and starts the loaded song of the costume; in stages with a boss it only restores the
 * volume. */
void music_startCostume(void)
{
    if (preference_disable_bgm || D_006477E8->state != 3)
        return;

    if (!D_006477E8->mode) {
        bgm_pause(D_006477E8->handle);
        music_fadeTo(1.0f, 0.0f);
        State *current = D_006477E8;
        current->result = costumeBgm_play();
        if (!current->notified && player_isMagician()) {
            SpuCache_requestExchange(D_006981D0);
            current->notified = 1;
        }
    } else {
        music_fadeTo(1.0f, 0.33f);
    }

    if (player_isMagician()) {
        D_006477E8->state = 5;
        return;
    }
    D_006477E8->state = 4;
}
