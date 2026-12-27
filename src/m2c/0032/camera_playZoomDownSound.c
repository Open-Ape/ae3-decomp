#include "common.h"

typedef struct {
    s32 a[8];
} S __attribute__((aligned(16)));

extern S D_00709590;
s32 sound_play(S *);
extern S D_007095B0;



/* Plays the sound for leaving the view of the scope or the radar. */
void camera_playZoomDownSound(void) {
    S s = D_007095B0;
    sound_play(&s);
}
